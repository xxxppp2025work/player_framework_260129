#include "media_loader.h"
#include "media_log.h"
#include "common/log.h"

namespace OHOS {
namespace Media {
namespace {
    using namespace Plugins::HttpPlugin;
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_SYSTEM_PLAYER, "MediaLoader"};
}

MediaLoader::MediaLoader(std::string url) : url_(url) {
    downloadTask_ = std::make_shared<Task>("OS_Custom_Dlr", "", TaskType::SINGLETON, TaskPriority::HIGH, false);
    readTask_ = std::make_shared<Task>("OS_Custom_Read", "", TaskType::SINGLETON, TaskPriority::HIGH, false);
    interruptedTask_ = std::make_shared<Task>("OS_Custom_Interrupted", "", TaskType::SINGLETON, TaskPriority::HIGH, false);
    isSupportLocalCache_ = true;
    MEDIA_LOG_I("MediaLoader construtor");
}

int64_t MediaLoader::Open(std::shared_ptr<LoadingRequest>& request) {
    MEDIA_LOG_I("MediaLoader Open");
    FALSE_RETURN_V_MSG_E(request != nullptr, -1, "request is nullptr");
    std::lock_guard<std::mutex> lock(mutex_);
    ++uuid_;
    requestMap_[uuid_] = std::make_shared<CustomLoaderCallback>(url_, uuid_, request, downloadTask_, readTask_, interruptedTask_);
    if (!isSupportLocalCache_) {
        requestMap_[uuid_]->RemoveCacheFile();
    }
    requestMap_[uuid_]->Open(request);
    return uuid_;
}

void MediaLoader::Read(int64_t uuid, int64_t requestedOffset, int64_t requestedLength) {
    MEDIA_LOG_W("Read requestedOffset: " PUBLIC_LOG_D64" requestedLength: " PUBLIC_LOG_D64, requestedOffset, requestedLength);
    auto request = requestMap_.find(uuid);
    if (request == requestMap_.end()) {
        MEDIA_LOG_I("Reading error: " PUBLIC_LOG_D64, uuid);
        return;
    }
    if (!isSupportLocalCache_) {
        requestMap_[uuid_]->RemoveCacheFile();
    }
    request->second->Read(uuid, requestedOffset, requestedLength);
}

void MediaLoader::Close(int64_t uuid) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (uuid == -1) {
        isSupportLocalCache_ = false;
        return; 
    }
    auto it = requestMap_.find(uuid);
    if (it != requestMap_.end()) {
        it->second->Close(uuid);
        requestMap_.erase(it);
    }
}
} // namespace Media
} // namespace OHOS