#ifndef MEDIA_TAIHE_RESULT_H
#define MEDIA_TAIHE_RESULT_H

#include <shared_mutex>
#include "audio_info.h"
#include "audio_effect.h"
#include "avmetadatahelper.h"
#include "avplayer_callback_taihe.h"
#include "common_taihe.h"
#include "ohos.multimedia.media.proj.hpp"
#include "ohos.multimedia.media.impl.hpp"
#include "player.h"
#include "task_queue.h"

namespace ANI::Media {
using namespace taihe;
using namespace ohos::multimedia::media;
using TaskRet = std::pair<int32_t, std::string>;

class MediaTaiheResult {
public:
    virtual ~MediaTaiheResult() = default;
    virtual ani_ref GetTaiheResult(ani_env *env, ani_ref &result) = 0;
};

class MediaTaiheResultInt : public MediaTaiheResult {
public:
    explicit MediaTaiheResultInt(int32_t value)
        : value_(value)
    {
    }
    ~MediaTaiheResultInt() override = default;
    ani_ref GetTaiheResult(ani_env *env, ani_ref &result) override;
private:
    int32_t value_;
};

class MediaTaiheResultDouble : public MediaTaiheResult {
public:
    explicit MediaTaiheResultDouble(double value)
        : value_(value)
    {
    }
    ~MediaTaiheResultDouble() override = default;
    ani_ref GetTaiheResult(ani_env *env, ani_ref &result) override;
private:
    double value_;
};

class MediaTaiheResultLong : public MediaTaiheResult {
public:
    explicit MediaTaiheResultLong(long value)
        : value_(value)
    {
    }
    ~MediaTaiheResultLong() override = default;
    ani_ref GetTaiheResult(ani_env *env, ani_ref &result) override;
private:
    long value_;
};

class MediaTaiheResultBoolean : public MediaTaiheResult {
public:
    explicit MediaTaiheResultBoolean(bool value)
        : value_(value)
    {
    }
    ~MediaTaiheResultBoolean() override = default;
    ani_ref GetTaiheResult(ani_env *env, ani_ref &result) override;
private:
    bool value_;
};

class MediaTaiheResultIntArray : public MediaTaiheResult {
public:
    explicit MediaTaiheResultIntArray(std::vector<int32_t> value)
        : value_(value)
    {
    }
    ~MediaTaiheResultIntArray() override = default;
    ani_ref GetTaiheResult(ani_env *env, ani_ref &result) override;
private:
    std::vector<int32_t> value_;
};

struct AVPlayerContext {
    AVPlayerContext() = default;
    ~AVPlayerContext() = default;

    ani_ref TaiheCallback(ani_object callback);
    ani_ref TaihePromise();
    ani_ref GetRet();
    void CompleteCallback();
    void Callback(ani_env *env, const AVPlayerContext *context, ani_ref *args);
    void SignError(int32_t code, const std::string &message, bool del);
    void CheckTaskResult(bool isTimeLimited = false, uint32_t milliseconds = 0)
    {
        if (asyncTask != nullptr) {
            auto result = isTimeLimited ? asyncTask->GetResultWithTimeLimit(milliseconds) : asyncTask->GetResult();
            if (result.HasResult() && result.Value().first != MSERR_EXT_API9_OK) {
                SignError(result.Value().first, result.Value().second, false);
            }
        }
    }
    ani_ref TaiheGetUndefined(ani_env *env);

    ani_ref promiseRef_ = nullptr;
    std::unique_ptr<MediaTaiheResult> TaiheResult;
    ani_ref callbackRef_ = nullptr;
    ani_resolver deferred_;
    bool errFlag = false;
    int32_t errCode = 0;
    std::string errMessage = "";
    bool delFlag = true;
    std::shared_ptr<TaskHandler<TaskRet>> asyncTask = nullptr;
    std::vector<Format> trackInfoVec_;
};

struct TaihePromiseAndCallback {
    bool success;
    int32_t errorCode;
    std::optional<uintptr_t> object;

    static TaihePromiseAndCallback Success(uintptr_t object = 0)
    {
        return {true, MSERR_EXT_API9_OK, object};
    }

    static TaihePromiseAndCallback Failure(int32_t code)
    {
        return {false, code, std::nullopt};
    }
};

} // namespace ANI::Media

#endif // MEDIA_TAIHE_RESULT_H
