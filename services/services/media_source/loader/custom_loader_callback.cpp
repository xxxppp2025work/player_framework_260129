void CustomLoaderCallback::RequestData(const std::shared_ptr<LoadingRequest>& request, int64_t start, int64_t length)
{
    if (!requestHandler_->GetClient()) {
        MEDIA_LOG_I("RequestData requestHandler GetClient is null");
        auto client = Plugins::HttpPlugin::NetworkClient::GetInstance(&RxHeaderData, &RxBodyData, this);
        client->init();
        requestHandler_->SetClient(client);
    }
    requestHandler_->Request(start, length, request->GetUrl(), request->GetHeader(), request, uuid_);
}

size_t CustomLoaderCallback::RxHeaderData(void* buffer, size_t size, size_t nitems, void* userParam)
{
    MEDIA_LOG_I("RxHeaderData In");
    auto mediaDownloader = static_cast<CustomLoaderCallback*>(userParam);
    size_t dataLen = size * nitems;
    if (mediaDownloader->isFirstCallback_) {
        MEDIA_LOG_I("receive first callback");
        mediaDownloader->task_->SubmitJobOnce([mediaDownloader] {
            FALSE_RETURN_MSG(mediaDownloader->requestHandler_->GetClient() != nullptr, "client is nullptr");
            mediaDownloader->requestHandler_->GetClient()->Close(false);
            mediaDownloader->requestHandler_->GetClient()->Deinit();
            mediaDownloader->requestHandler_->SetClient(nullptr);
        }, 100, false);
        mediaDownloader->isFirstCallback_ = false;
        return dataLen;
    }
    if (mediaDownloader->path_.empty()) {
        MEDIA_LOG_W("mediaDownloader path is empty");
        return dataLen;
    }
    if (!mediaDownloader->isSupportLocalCache_) {
        AppendToBuffer(mediaDownloader, static_cast<const uint8_t*>(buffer), static_cast<int64_t>(dataLen));
        return dataLen;
    }
    mediaDownloader->requestHandler_->OnBodyReceived(buffer, size, nitems);
    return dataLen;
}

void CustomLoaderCallback::AppendToBuffer(CustomLoaderCallback* downloader, const uint8_t* buffer, int64_t dataLen)
{
    if (!downloader || !buffer || dataLen == 0) {
        MEDIA_LOG_E("invalid arguments");
        return;
    }

    if (downloader->currentOffset_ + dataLen > downloader->currentLen_) {
        MEDIA_LOG_I("currentoffset: " PUBLIC_LOG_D64 "; dataLen: " PUBLIC_LOG_D64 "; currentLen: " PUBLIC_LOG_D64,
            downloader->currentOffset_, dataLen, downloader->currentLen_);
        return;
    }

    if (memcpy_s(downloader->currentBuffer_ + downloader->currentOffset_,
        downloader->currentLen_ - downloader->currentOffset_, buffer, dataLen) != EOK) {
        MEDIA_LOG_E("memcpy failed");
        return;
    }
    downloader->currentOffset_ += dataLen;
    MEDIA_LOG_I("appendTobuffer success, dataLen: " PUBLIC_LOG_D64 "; offset: " PUBLIC_LOG_D64,
        dataLen, downloader->currentOffset_);
}

void CustomLoaderCallback::RemoveCacheFile()
{
    MEDIA_LOG_I("RemoveCacheFile in");
    isSupportLocalCache_ = true;
}

void CustomLoaderCallback::DownloadUnsupportRangeAndCache(int64_t uuid, int64_t requestedOffset,
    int64_t requestedLength, const std::weak_ptr<CustomLoaderCallback>& weakThis)
{
    if (!requestHandler_->GetClient() || firstRequest_) {
        MEDIA_LOG_I("first request set RxBodyDataUnsupportRangeAndCache");
        auto client = Plugins::HttpPlugin::NetworkClient::GetInstance(&RxHeaderData, &RxBodyDataUnsupportRangeAndCache, this);
        client->Init();
        requestHandler_->SetClient(client);
        firstRequest_ = false;
    }
    request_->RespondHeader(uuid, headerMap_, "");
    if (!isDownload_) {
        MEDIA_LOG_I("not have download task, submit new task");
        task_->SubmitJobOnce([weakThis] {
            auto self = weakThis.lock();
            if (!self) {
                MEDIA_LOG_I("self is nullptr");
                return;
            }
            self->isDownload_ = true;
            self->RequestData(self->request_, 0, -1);
            self->isDownload_ = false;
            if (!self->isInterruptedNewDownLoad_) {
                MEDIA_LOG_I("download end");
                if (self->size_ == -1) {
                    self->size_ = self->cacheOffset_ + self->data_size;
                }
                self->data_size = SHARD_SIZE;
                pthread_cond_signal(&self->cond_return);
            }
        });
    }

    readTask_->SubmitJobOnce([weakThis, uuid, requestedOffset, requestedLength] {
        auto self = weakThis.lock();
        if (!self) {
            MEDIA_LOG_I("self is nullptr");
            return;
        }
        pthread_mutex_lock(&self->mutex);
        if (self->data_size != SHARD_SIZE) {
            MEDIA_LOG_I("data_size is under 4MB, wait download");
            pthread_cond_wait(&self->cond_return, &self->mutex);
            MEDIA_LOG_I("wait download end");
        }

        int64_t start = requestedOffset;
        int64_t len = requestedLength;
        bool noSizeAndRequest = false;
        if (len == -1) {
            len = self->size_;
        } 
        if (len == -1) {
            MEDIA_LOG_I("requestedLength: -1, len: -1");
            len = INT64_MAX;
            noSizeAndRequest = true;
        }
        int64_t read = 0;
        while (read < len) {
            if (self->isInterruptNeeded_) {
                MEDIA_LOG_I("Interrupt");
                break;
            }
            MEDIA_LOG_I("return data has read: " PUBLIC_LOG_D64 "; requestedLength: " PUBLIC_LOG_D64, read, len);
            if (start > self->cacheOffset_ + SHARD_SIZE) {
                MEDIA_LOG_I("need redownload cachedata, start: " PUBLIC_LOG_D64 "; cacheOffset: " PUBLIC_LOG_D64, start, self->cacheOffset_);
                self->cacheOffset_ += SHARD_SIZE;
                self->data_size = 0;
                memset(self->buffer_, 0, SHARD_SIZE);
                pthread_cond_signal(&self->cond_download);
                pthread_cond_wait(&self->cond_return, &self->mutex);
                if (noSizeAndRequest && self->size_ != -1) {
                    len = self->size_;
                }
                continue;
            }
        }
        if (start < self->cacheOffset_) {
            MEDIA_LOG_I("need download from start");
            self->isInterruptedNewDownLoad_ = true;
            self->data_size = 0;
            pthread_cond_signal(&self->cond_download);
            self->Redownload(uuid, requestedOffset, requestedLength, weakThis);
            pthread_cond_wait(&self->cond_return, &self->mutex);
            if (noSizeAndRequest && self->size_ != -1) {
                len = self->size_;
            }
            continue;
        }
        int64_t bufferStart = start % SHARD_SIZE;
        int32_t readLen = start + SHARD_SIZE - bufferStart > requestedOffset + len ? 
            (requestedOffset + len) % SHARD_SIZE - bufferStart : SHARD_SIZE - bufferStart;
        auto buffer = std::make_shared<AVSharedMemoryBase>(readLen, AVSharedMemory::FLAGS_READ_WRITE, "userBuffer");
        buffer->Init();
        memcpy_s(buffer->GetBase(), readLen, self->buffer_ + bufferStart, readLen);
        MEDIA_LOG_I("respondData start: " PUBLIC_LOG_D64 "; readLen: " PUBLIC_LOG_D64, start, readLen);
        self->request_->respondData(uuid, start, buffer);
        start += readLen;
        read += readLen;
        if (bufferStart + readLen == SHARD_SIZE) {
            self->cacheOffset_ += SHARD_SIZE;
            self->data_size = 0;
            memset(self->buffer_, 0, SHARD_SIZE);
            MEDIA_LOG_I("data return thread wait, notify download thread");
            pthread_cond_signal(&self->cond_download);
            pthread_cond_wait(&self->cond_return, &self->mutex);
        }
        if (noSizeAndRequest && self->size_ != -1) {
            len = self->size_;
        }
        if (requestedLength == -1) {
            self->request_->FinishLoading(uuid, 0);
        }
        pthread_mutex_unlock(&self->mutex);
    });
}

size_t CustomLoaderCallback::RxBodyDataUnsupportRangeAndCache(void* buffer, size_t size, size_t nitems, void* userParam)
{
    auto downloader = static_cast<CustomLoaderCallback*>(userParam);
    pthread_mutex_lock(&downloader->mutex);
    size_t dataLen = size * nitems;
    uint8_t* tempBuffer = static_cast<uint8_t*>(buffer);
    if (dataLen + downloader->data_size > SHARD_SIZE) {
        MEDIA_LOG_I("download data need write with slice");
        size_t writeLen = 0;
        size_t needWriteLen = dataLen;
        while (needWriteLen > 0) {
            int len = needWriteLen + downloader->data_size > SHARD_SIZE ? SHARD_SIZE - downloader->data_size : needWriteLen;
            memcpy_s(downloader->buffer_ + downloader->data_size, len, tempBuffer + writeLen, len);
            downloader->data_size += len;
            writeLen += len;
            needWriteLen -= len;
            if (downloader->data_size == SHARD_SIZE) {
                MEDIA_LOG_I("download thread wait, notify data return thread:");
                pthread_cond_signal(&downloader->cond_return);
                pthread_cond_wait(&downloader->cond_download, &downloader->mutex);
            }
        }
    } else {
        memcpy_s(downloader->buffer_ + downloader->data_size, SHARD_SIZE - downloader->data_size, tempBuffer, dataLen);
        downloader->data_size += dataLen;
        if (downloader->data_size == SHARD_SIZE) {
            MEDIA_LOG_I("download thread wait, notify data return thread:");
            pthread_cond_signal(&downloader->cond_return);
            pthread_cond_wait(&downloader->cond_download, &downloader->mutex);
        }
    }
    pthread_mutex_unlock(&downloader->mutex);
    return dataLen;
}

void CustomLoaderCallback::Redownload(int64_t requestedOffset, int64_t requestedLength, const std::weak_ptr<CustomLoaderCallback>& weakThis)
{
    interruptedTask_->SubmitJobOnce([weakThis] {
        auto self = weakThis.lock();
        if (!self) {
            MEDIA_LOG_I("self is nullptr");
            return;
        }
        FALSE_RETURN_MSG(self->requestHandler_->GetClient() != nullptr, "client is nullptr");
        self->requestHandler_->GetClient()->Close(false);
        self->requestHandler_->GetClient()->Deinit();
        self->requestHandler_->SetClient(nullptr);
        self->isInterruptedNewDownLoad_ = true;
    });
    task_->SubmitJobOnce([weakThis] {
        auto self = weakThis.lock();
        if (!self) {
            MEDIA_LOG_I("self is nullptr");
            return;
        }
        self->isInterruptedNewDownLoad_ = false;
        self->isDownload_ = true;
        self->data_size = 0;
        self->cacheOffset_ = 0;
        memset(self->buffer_, 0, SHARD_SIZE);
        auto client = Plugins::HttpPlugin::NetworkClient::GetInstance(&RxHeaderData, &RxBodyDataUnsupportRangeAndCache, self.get());
        client->Init();
        self->requestHandler_->SetClient(client);
        MEDIA_LOG_I("read requestedOffset: 0, requestedLength: -1");
        self->RequestData(self->request_, 0, -1);
        self->isDownload_ = false;
        if (!self->isInterruptedNewDownLoad_) {
            MEDIA_LOG_I("download end");
            self->data_size = SHARD_SIZE;
            pthread_cond_signal(&self->cond_return);
        }
    });
}



