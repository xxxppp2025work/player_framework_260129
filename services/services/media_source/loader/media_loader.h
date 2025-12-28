#ifndef MEDIA_LOADER_H
#define MEDIA_LOADER_H

#include <string>
#include <memory>
#include <map>
#include "osal/task/task.h"
#include "osal/task/mutex.h"
#include "loading_request.h"
#include "custom_loader_callback.h"

namespace OHOS {
namespace Media {

class MediaLoader : public LoaderCallback, public std::enable_shared_from_this<MediaLoader> {
public:
    explicit MediaLoader(std::string url);
    int64_t Open(std::shared_ptr<LoadingRequest>& request) override;
    void Read(int64_t uuid, int64_t requestedOffset, int64_t requestedLength) override;
    void Close(int64_t uuid) override;

private:
    std::string url_;
    std::shared_ptr<Task> downloadTask_;
    std::shared_ptr<Task> readTask_;
    std::shared_ptr<Task> interruptedTask_;
    std::map<int64_t, std::shared_ptr<CustomLoaderCallback>> requestMap_;
    int64_t uuid_ = 0;
    std::mutex mutex_;
    std::atomic<bool> isSupportLocalCache_;
};
} // namespace Media
} // namespace OHOS
#endif // MEDIA_LOADER_H