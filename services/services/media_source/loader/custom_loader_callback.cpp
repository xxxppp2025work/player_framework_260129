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

} // namespace Media
} // namespace OHOS