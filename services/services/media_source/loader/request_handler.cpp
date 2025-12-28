#include "request_handler.h"
#include "common/log.h"
#include <cstring>

namespace OHOS {
namespace Media {
namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_SYSTEM_PLAYER, "RequestHandler" };
}

RequestHandler::RequestHandler(std::shared_ptr<Plugins::HttpPlugin::NetworkClient> client): client_(client) {}

void RequestHandler::Request(int64_t start, int64_t length, const std::string& url,
    const std::map<std::string, std::string>& headers, std::shared_ptr<LoadingRequest> request, int64_t uuid) {
    request_ = request;
    uuid_ = uuid;

    Plugins::HttpPlugin::RequestInfo sourceInfo;
    sourceInfo.url = url;
    sourceInfo.httpHeader = headers;
    sourceInfo.timeoutMs = 5000;

    auto weakThis = weak_from_this();
    auto handleResponseCb = [weakThis](int32_t clientCode, int32_t serverCode, Status ret) {
        MEDIA_LOG_W("HandleResponseCb clientCode: %{public}d serverCode %{public}d", clientCode, serverCode);
        auto self = weakThis.lock();
        if (!self) {
            return;
        }

        self->clientCode_ = clientCode;
        if (ret != Status::OK) {
            self->request_->FinishLoading(self->uuid_, 5);
            self->SetClosed(true);
        }
    };
    MEDIA_LOG_I("RequestHandler::Request start");
    client_->RequestData(start, length, sourceInfo, handleResponseCb);
}

void RequestHandler::OnHeaderReceived(void* buffer, size_t size, size_t nitems) {
    MEDIA_LOG_I("RequestHandler::OnHeaderReceived");
    size_t dataLen = size * nitems;
    headerParser_->PutValueToMap(headerMap_, buffer, dataLen);
}

void RequestHandler::OnBodyReceived(void* buffer, size_t size, size_t nitems) {
    MEDIA_LOG_I("RequestHandler::OnBodyReceived");

    std::string dataPath = urlDir_ + "/" + path_ + ".data";
    size_t dataLen = size * nitems;

    if (fileCacheManager_->Write(dataPath, buffer, dataLen) != 0) {
        MEDIA_LOG_W("WriteCacheData error");
        return;
    }

    if (cacheManager_) {
        cacheManager_->FlushWriteLength("", dataLen);
    }
}

void RequestHandler::SetIsFirstCallback(bool isFirst) {
    isFirstCallback_.store(isFirst);
}

void RequestHandler::SetPath(const std::string& path) {
    path_ = path;
}

void RequestHandler::SetUrlDir(const std::string& urlDir) {
    urlDir_ = urlDir;
}

void RequestHandler::SetCacheManager(std::shared_ptr<StreamCacheManager> cacheManager) {
    cacheManager_ = cacheManager;
}

void RequestHandler::SetFileCacheManager(std::shared_ptr<FileCacheManager> fileCacheManager) {
    fileCacheManager_ = fileCacheManager;
}

void RequestHandler::SetHeaderParser(std::shared_ptr<HttpHeaderParser> parser) {
    headerParser_ = parser;
}

std::map<std::string, std::string> RequestHandler::GetHeaders() const {
    return headerMap_;
}

bool RequestHandler::IsHeaderResponded() const {
    return isHeaderResponded_.load();
}

void RequestHandler::SetHeaderResponded(bool responded) {
    isHeaderResponded_.store(responded);
}

bool RequestHandler::IsClosed() const {
    return isClosed_.load();
}

void RequestHandler::SetClosed(bool closed) {
    isClosed_.store(closed);
}
void RequestHandler::SetClient(const std::shared_ptr<Plugins::HttpPlugin::NetworkClient>& client) {
    client_ = client;
}

std::shared_ptr<Plugins::HttpPlugin::NetworkClient> RequestHandler::GetClient() {
    return client_;
}

int32_t RequestHandler::GetClientCode()
{
    return clientCode_;
}

std::string RequestHandler::GetPath()
{
    return path_;
}
} // namespace Media
} // namespace OHOS