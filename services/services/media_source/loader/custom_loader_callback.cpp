#include "custom_loader_callback.h"
#include <filesystem>
#include <functional>
#include "media_log.h"
#include "common/log.h"
#include <iomanip>
#include <sstream>
#include <sys/stat.h>   // 必须包含，定义 S_IRUSR, S_IWUSR 等权限位
#include <fcntl.h>      // 已有，但确保在 sys/stat.h 后

namespace fs = std::filesystem;

namespace OHOS {
namespace Media {
namespace {
    constexpr int64_t SHARD_SIZE = 4 * 1024 * 1024;
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_SYSTEM_PLAYER, "CustomLoaderCallback" };
}

CustomLoaderCallback::CustomLoaderCallback(const std::string& url, int64_t uuid,
    const std::shared_ptr<LoadingRequest>& request, const std::shared_ptr<Task>& task,
    const std::shared_ptr<Task>& readTask, const std::shared_ptr<Task>& interruptedTask)
    : url_(url), uuid_(uuid), request_(request), task_(task), readTask_(readTask), interruptedTask_(interruptedTask),
      cacheManager_(StreamCacheManager::Create()),
      fileCacheManager_(FileCacheManager::Create()),
      headerParser_(std::make_shared<HttpHeaderParser>()),
      requestHandler_(std::make_shared<RequestHandler>(nullptr)),
      isFirstCallback_(false),
      isHeaderResponded_(false),
      isSupportLocalCache_(true),
      isClosed_(false) {
    requestHandler_->SetCacheManager(cacheManager_);
    requestHandler_->SetFileCacheManager(fileCacheManager_);
    requestHandler_->SetHeaderParser(headerParser_);
    buffer_ = static_cast<uint8_t *>(malloc(SHARD_SIZE));
}

CustomLoaderCallback::~CustomLoaderCallback()
{
    if (requestHandler_->GetClient()) {
        requestHandler_->GetClient()->Deinit();
        requestHandler_->GetClient()->Close(false);
        requestHandler_->SetClient(nullptr);
    }
}

int64_t CustomLoaderCallback::Open(std::shared_ptr<LoadingRequest>& request)
{
    FALSE_RETURN_V_MSG_E(request != nullptr, -1, "request is nullptr");
    std::lock_guard<std::mutex> lock(mutex_);
    request_ = request;
 
    auto urlStr = cacheManager_->GetMediaCache(url_);
    if (urlStr.empty()) {
        MEDIA_LOG_I("url not exist");
        isFirstCallback_.store(true);
        RequestData(request, 0, 0);
        headerMap_ = requestHandler_->GetHeaders();
        CreateUrlDir();
        return uuid_;
    }
 
    urlDir_ = urlStr;
    std::string headerPath = urlDir_ + "/" + std::to_string(std::hash<std::string>()(request->GetUrl())) + ".header";
 
    if (!fs::exists(headerPath)) {
        MEDIA_LOG_I("header file not exist");
        isHeaderResponded_.store(false);
        isFirstCallback_.store(true);
        RequestData(request, 0, 0);
        headerMap_ = requestHandler_->GetHeaders();
        CreateUrlDir();
        return uuid_;
    }
 
    std::ifstream file(headerPath);
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    headerMap_ = headerParser_->ParseHTTPHeaders(content);
    CreateUrlDir();
    return uuid_;
}

void CustomLoaderCallback::CreateUrlDir()
{
    if (requestHandler_->GetClientCode() == 7) {
        return; // 模拟无网
    }
    
    auto contentLength = headerMap_.find("content-length");
    if (contentLength != headerMap_.end()) {
        size_ = std::stoll(contentLength->second);
    }

    auto type = headerMap_.find("content-type");
    if (type != headerMap_.end()) {
        type_ = type->second;
    }

    auto rangeValue = headerMap_.find("content-range");
    auto acceptRanges = headerMap_.find("accept-ranges");
    randomAccess_ = (rangeValue != headerMap_.end() || acceptRanges != headerMap_.end());

    if (cacheManager_ && cacheManager_->GetMediaCache(url_).empty()) {
        cacheManager_->CreateMediaCache(url_, type_, randomAccess_, size_);
    }

    urlDir_ = cacheManager_->GetMediaCache(url_);
    std::string headerPath = urlDir_ + "/" + std::to_string(std::hash<std::string>()(request_->GetUrl())) + ".header";
    if (!fs::exists(headerPath)) {
        // 写入 header 文件
        int fd = open(headerPath.c_str(), O_WRONLY | O_CREAT, 0644);
        if (fd != -1) {
            for (const auto& [key, value] : headerMap_) {
                std::string line = key + ": " + value + "\r\n";
                write(fd, line.c_str(), line.size());
            }
            write(fd, "\r\n", 2);
            close(fd);
        }
    }
    requestHandler_->SetUrlDir(urlDir_);
    MEDIA_LOG_I("RxBodyData first come randomAccess_ %{public}d", randomAccess_);
}

void CustomLoaderCallback::Read(int64_t uuid, int64_t requestedOffset, int64_t requestedLength)
{
    MEDIA_LOG_W(PUBLIC_LOG_D64 "Read requestedOffset: " PUBLIC_LOG_D64" requestedLength: " PUBLIC_LOG_D64
        " randomAccess_ = " PUBLIC_LOG_D32, uuid, requestedOffset, requestedLength, randomAccess_);

    if (!requestHandler_->GetClient()) {
        MEDIA_LOG_I("Read requestHandler_->GetClient() is null");
        auto client = Plugins::HttpPlugin::NetworkClient::GetInstance(&RxHeaderData, &RxBodyData, this);
        client->Init();
        requestHandler_->SetClient(client);
    }

    auto weakThis = weak_from_this();

    if (!randomAccess_) {
        if (!isSupportLocalCache_) {
            DownloadNotCaheAndNotSupportRange(uuid, requestedOffset, requestedLength, weakThis);
            return;
        }
        request_->RespondHeader(uuid, headerMap_, "");
        MEDIA_LOG_I("not support random");
        path_ = std::to_string(std::hash<std::string>()(request_->GetUrl())) + "_" + std::to_string(0);
        requestHandler_->SetPath(path_);

        task_->SubmitJobOnce([weakThis, requestedOffset, requestedLength] {
            auto self = weakThis.lock();
            if (!self) {
                return;
            }

            std::string dataPath = self->urlDir_ + "/" + self->path_ + ".data";
            if (self->size_ != -1 && self->fileCacheManager_->GetSize(dataPath) != self->size_) {
                self->fileCacheManager_->Clear(dataPath);
            }

            if (!fs::exists(dataPath)) {
                self->RequestData(self->request_, requestedOffset, requestedLength);
            }
        });
        std::function<void()> job = [weakThis, uuid, requestedOffset, requestedLength] {
            auto self = weakThis.lock();
            if (!self) {
                return;
            }

            std::string dataPath = self->urlDir_ + "/" + self->path_ + ".data";
            while (!fs::exists(dataPath)) {
                usleep(10000);
            }

            int64_t fileSize = self->fileCacheManager_->GetSize(dataPath);
            int64_t readLength = (requestedLength == -1) ? fileSize : requestedLength;

            while (fileSize < requestedOffset + readLength) {
                usleep(10000);
                fileSize = self->fileCacheManager_->GetSize(dataPath);
            }

            auto buffer = std::make_shared<AVSharedMemoryBase>(static_cast<int32_t>(readLength),
                AVSharedMemory::FLAGS_READ_WRITE, "userBuffer");
            buffer->Init();

            if (self->fileCacheManager_->Read(dataPath, buffer->GetBase(), requestedOffset, readLength) != 0) {
                self->request_->FinishLoading(uuid, 1);
                return;
            }
            MEDIA_LOG_I("Read requestedOffset: " PUBLIC_LOG_D64" readLength: " PUBLIC_LOG_D64,
                requestedOffset, readLength);
            self->request_->RespondData(uuid, requestedOffset, buffer);
            if (requestedLength == -1) {
                self->request_->FinishLoading(uuid, 0);
            }
        };

        if (size_ == -1) {
            task_->SubmitJobOnce(job);
        } else {
            readTask_->SubmitJobOnce(job);
        }
        return;
    }
    curOffset_ = requestedOffset;
    readTask_->SubmitJobOnce([weakThis, uuid, requestedOffset, requestedLength] {
        MEDIA_LOG_I("start RequestData requestedOffset: " PUBLIC_LOG_D64 ", len = " PUBLIC_LOG_D64,
            requestedOffset, requestedLength);
        auto self = weakThis.lock();
        if (!self) {
            return;
        }

        if (!self->isHeaderResponded_.load()) {
            self->isHeaderResponded_.store(true);
            self->request_->RespondHeader(uuid, self->headerMap_, "");
        }

        // 不支持落盘的片源
        if (!self->isSupportLocalCache_) {
            std::lock_guard<std::mutex> lock(self->mutex_);
            self->path_ = "1";
            self->currentLen_ = (requestedLength <= 0) ? self->size_ - requestedOffset: requestedLength;
            self->currentBuffer_ = static_cast<uint8_t *>(malloc(self->currentLen_));
            if (self->currentBuffer_ == nullptr) {
                MEDIA_LOG_I("malloc is failed");
                return;
            }
            self->RequestData(self->request_, requestedOffset, self->currentLen_);
            if (self->isClosed_.load()) {
                std::free(self->currentBuffer_);
                self->currentBuffer_ = nullptr;
                self->currentOffset_ = 0;
                return;
            }
            auto buffer = std::make_shared<AVSharedMemoryBase>(static_cast<int32_t>(self->currentLen_),
                AVSharedMemory::FLAGS_READ_WRITE, "userBuffer");
            buffer->Init();
            int32_t len = buffer->Write(self->currentBuffer_, self->currentLen_, 0);
            MEDIA_LOG_I("Write requestedOffset: " PUBLIC_LOG_D64 " fileReadLen: " PUBLIC_LOG_D64 ",len = " PUBLIC_LOG_D32,
                requestedOffset, self->currentLen_, len);
            self->request_->RespondData(uuid, requestedOffset, buffer);
            if (requestedLength == -1) {
                self->request_->FinishLoading(uuid, 0);
            }

            // 清除内存变量buffer
            memset_s(self->currentBuffer_, self->currentLen_, 0, self->currentLen_);
            std::free(self->currentBuffer_);
            self->currentOffset_ = 0;
            self->currentBuffer_ = nullptr;
            return;
        }

        int startIndex = requestedOffset / SHARD_SIZE;
        int requestLength = (requestedLength <= 0) ? self->size_ : requestedLength;
        int end = requestedOffset + requestLength;
        int endIndex = (end - 1) / SHARD_SIZE;
        int sizeMaxIndex = (self->size_ - 1) / SHARD_SIZE;

        for (int i = startIndex; i <= endIndex; ++i) {
            self->path_ = std::to_string(std::hash<std::string>()(self->request_->GetUrl())) + "_" + std::to_string(i);
            self->requestHandler_->SetPath(self->path_);
            std::string dataPath = self->urlDir_ + "/" + self->path_ + ".data";
            int len = (i == sizeMaxIndex) ? (self->size_ % SHARD_SIZE) : SHARD_SIZE;

            MEDIA_LOG_I("start RequestData startIndex %{public}d endIndex %{public}d", startIndex, endIndex);
            if (!self->fileCacheManager_->IsValid(dataPath, len)) {
                self->RequestData(self->request_, i * SHARD_SIZE, len);
            }

            if (self->curOffset_ != requestedOffset) {
                MEDIA_LOG_I("drop requestedOffset: " PUBLIC_LOG_D64, requestedOffset);
                break;
            }

            int64_t fileSize = self->fileCacheManager_->GetSize(dataPath);
            if (self->isClosed_.load()) {
                return;
            }

            int endOffset = requestedOffset + requestLength - 1;
            int fileBeg = (i == startIndex) ? (requestedOffset % SHARD_SIZE) : 0;
            int fileEnd = (i == endIndex) ? (endOffset % SHARD_SIZE) : (SHARD_SIZE - 1);
            if (fileEnd >= fileSize) fileEnd = fileSize;
            int fileReadLen = (fileEnd >= fileBeg) ? (fileEnd - fileBeg + 1) : 0;

            if (fileReadLen <= 0) {
                continue;
            }

            auto buffer = std::make_shared<AVSharedMemoryBase>(static_cast<int32_t>(fileReadLen),
                AVSharedMemory::FLAGS_READ_WRITE, "userBuffer");
            buffer->Init();

            if (self->fileCacheManager_->Read(dataPath, buffer->GetBase(), fileBeg, fileReadLen) != 0) {
                self->request_->FinishLoading(uuid, 1);
                return;
            }
            int64_t offset = i * SHARD_SIZE + fileBeg;
            MEDIA_LOG_I("RespondData offset: " PUBLIC_LOG_D64" fileReadLen: " PUBLIC_LOG_D32,
                offset, fileReadLen);
            auto ret = self->request_->RespondData(uuid, offset, buffer);
            if (ret < 0) {
                break;
            }
        }

        if (requestedLength == -1) {
            self->request_->FinishLoading(uuid, 0);
        }
    });
}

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
} // namespace Media
} // namespace OHOS