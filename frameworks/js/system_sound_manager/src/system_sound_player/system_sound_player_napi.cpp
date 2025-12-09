/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

 #include "system_sound_player_napi.h"

#include "system_sound_log.h"
#include "common_napi.h"
#include "access_token.h"
#include "accesstoken_kit.h"
#include "ipc_skeleton.h"
#include "tokenid_kit.h"
#include "ringtone_common_napi.h"

namespace {

/* Constants for array index */
const int32_t PARAM0 = 0;
const int32_t PARAM1 = 1;
// const int32_t PARAM2 = 2;

const int32_t ARGS_ONE = 1;
const int32_t ARGS_TWO = 2;
// const int32_t ARGS_THREE = 3;

constexpr OHOS::HiviewDFX::HiLogLabel LABEL = {LOG_CORE, LOG_DOMAIN_AUDIO_NAPI, "SystemSoundPlayerNapi"};
}

namespace OHOS {
namespace Media {

thread_local napi_ref SystemSoundPlayerNapi::sConstructor_ = nullptr;
std::shared_ptr<SystemSoundPlayer> SystemSoundPlayerNapi::sSystemSoundPlayer_ = nullptr;

SystemSoundPlayerNapi::SystemSoundPlayerNapi() : env_(nullptr) {}

SystemSoundPlayerNapi::~SystemSoundPlayerNapi() = default;

napi_status SystemSoundPlayerNapi::DefineClassProperties(napi_env env, napi_value &ctorObj)
{
    napi_property_descriptor system_sound_player_prop[] = {
        DECLARE_NAPI_FUNCTION("load", Load),
        DECLARE_NAPI_FUNCTION("play", Play),
        DECLARE_NAPI_FUNCTION("unload", Unload),
        DECLARE_NAPI_FUNCTION("release", Release),
        DECLARE_NAPI_FUNCTION("createSystemSoundPlayer", CreateSystemSoundPlayer),
    };

    return napi_define_class(env, SYSTEM_SOUND_PLAYER_NAPI_CLASS_NAME.c_str(), NAPI_AUTO_LENGTH,
        Construct, nullptr, sizeof(system_sound_player_prop) / sizeof(system_sound_player_prop[0]),
        system_sound_player_prop, &ctorObj);
}

napi_value SystemSoundPlayerNapi::Init(napi_env env, napi_value exports)
{
    napi_value ctorObj;
    int32_t refCount = 1;

    napi_status status = DefineClassProperties(env, ctorObj);
    if (status != napi_ok) {
        return nullptr;
    }

    status = napi_create_reference(env, ctorObj, refCount, &sConstructor_);
    if (status != napi_ok) {
        return nullptr;
    }

    status = napi_set_named_property(env, exports, SYSTEM_SOUND_PLAYER_NAPI_CLASS_NAME.c_str(), ctorObj);
    if (status != napi_ok) {
        return nullptr;
    }

    return exports;
}

napi_value SystemSoundPlayerNapi::Construct(napi_env env, napi_callback_info info)
{
    napi_status status;
    napi_value result = nullptr;
    napi_value thisVar = nullptr;

    napi_get_undefined(env, &result);
    status = napi_get_cb_info(env, info, nullptr, nullptr, &thisVar, nullptr);
    if (status == napi_ok && thisVar != nullptr) {
        std::unique_ptr<SystemSoundPlayerNapi> obj = std::make_unique<SystemSoundPlayerNapi>();
        if (obj != nullptr) {
            obj->env_ = env;
            obj->sSystemSoundPlayer_ = SystemSoundPlayerFactory::CreateSystemSoundPlayer();
            if (obj->sSystemSoundPlayer_ == nullptr) {
                MEDIA_LOGE("Failed to create sSystemSoundPlayer instance.");
                return result;
            }

            status = napi_wrap(env, thisVar, reinterpret_cast<void*>(obj.get()),
                               SystemSoundPlayerNapi::Destructor, nullptr, nullptr);
            if (status == napi_ok) {
                obj.release();
                return thisVar;
            } else {
                MEDIA_LOGE("Failed to wrap the native sysSoundMgr object with JS.");
            }
        }
    }

    return result;
}

void SystemSoundPlayerNapi::Destructor(napi_env env, void* nativeObject, void* finalize_hint)
{
    SystemSoundPlayerNapi *systemSoundPlayer = reinterpret_cast<SystemSoundPlayerNapi*>(nativeObject);
    if (systemSoundPlayer != nullptr) {
        systemSoundPlayer->~SystemSoundPlayerNapi();
    }
}

napi_value SystemSoundPlayerNapi::Load(napi_env env, napi_callback_info info)
{
    napi_value result = nullptr;
    napi_value thisVar = nullptr;
    napi_status status = napi_get_cb_info(env, info, nullptr, nullptr, &thisVar, nullptr);
    napi_get_undefined(env, &result);
    CHECK_AND_RETURN_RET_LOG(status == napi_ok && thisVar != nullptr, result, "Load: napi_get_cb_info failed");

    std::unique_ptr<SystemSoundPlayerAsyncContext> asyncContext = std::make_unique<SystemSoundPlayerAsyncContext>();
    status = napi_unwrap(env, thisVar, reinterpret_cast<void**>(&asyncContext->objectInfo));
    CHECK_AND_RETURN_RET_LOG(status == napi_ok && asyncContext->objectInfo != nullptr, result,
        "Load: napi_unwrap failed or objectInfo is nullptr");

    size_t argc = ARGS_ONE;
    napi_value argv[ARGS_ONE] = {0};
    status = napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    CHECK_AND_RETURN_RET_LOG(status == napi_ok && argc == ARGS_ONE, result, "Load: invalid number of arguments");

    napi_valuetype valueType = napi_undefined;
    status = napi_typeof(env, argv[0], &valueType);
    CHECK_AND_RETURN_RET_LOG(status == napi_ok && valueType == napi_number, result, "Load: type mismatch");

    napi_get_value_int32(env, argv[0], &asyncContext->systemSoundType);

    napi_value resource = nullptr;
    napi_create_string_utf8(env, "Load", NAPI_AUTO_LENGTH, &resource);

    status = napi_create_async_work(
        env, nullptr, resource, AsyncLoad,
        LoadAsyncCallbackComplete, static_cast<void*>(asyncContext.get()), &asyncContext->work
    );
    if (status != napi_ok) {
        napi_get_undefined(env, &result);
    } else {
        napi_queue_async_work(env, asyncContext->work);
        asyncContext.release();
    }

    return result;
}

void SystemSoundPlayerNapi::AsyncLoad(napi_env env, void *data)
{
    SystemSoundPlayerAsyncContext *context = static_cast<SystemSoundPlayerAsyncContext *>(data);
    auto obj = reinterpret_cast<SystemSoundPlayerNapi *>(context->objectInfo);
    ObjectRefMap objectGuard(obj);
    auto *napiSystemSoundPlayer = objectGuard.GetPtr();

    if (napiSystemSoundPlayer == nullptr || napiSystemSoundPlayer->systemSoundPlayer_ == nullptr) {
        MEDIA_LOGE("The system sound player is nullptr!");
        context->status = MSERR_INVALID_STATE;
        return;
    }

    napiSystemSoundPlayer->systemSoundPlayer_->Load(static_cast<SystemSoundType>(context->systemSoundType));
    context->status = MSERR_OK;
}

void SystemSoundPlayerNapi::LoadAsyncCallbackComplete(napi_env env, napi_status status, void *data)
{
    SystemSoundPlayerAsyncContext *context = static_cast<SystemSoundPlayerAsyncContext *>(data);

    if (context->deferred != nullptr) {
        if (context->status == MSERR_OK) {
            napi_value resultValue;
            napi_create_int32(env, context->result, &resultValue);
            napi_resolve_deferred(env, context->deferred, resultValue);
        } else {
            napi_value errValue;
            napi_create_int32(env, context->errCode, &errValue);
            napi_reject_deferred(env, context->deferred, errValue);
        }
    }

    delete context;
}

napi_value SystemSoundPlayerNapi::Play(napi_env env, napi_callback_info info)
{
    napi_value result = nullptr;
    size_t argc = ARGS_ONE;
    napi_value argv[ARGS_ONE] = {0};
    napi_value thisVar = nullptr;
    napi_status status = napi_get_cb_info(env, info, &argc, argv, &thisVar, nullptr);
    napi_get_undefined(env, &result);

    CHECK_AND_RETURN_RET_LOG(status == napi_ok && thisVar != nullptr, result,
        "Play: napi_get_cb_info failed or thisVar is null");

    std::unique_ptr<SystemSoundPlayerAsyncContext> asyncContext = std::make_unique<SystemSoundPlayerAsyncContext>();
    status = napi_unwrap(env, thisVar, reinterpret_cast<void**>(&asyncContext->objectInfo));
    CHECK_AND_RETURN_RET_LOG(status == napi_ok && asyncContext->objectInfo != nullptr, result,
        "Play: napi_unwrap failed or objectInfo is null");

    napi_valuetype valueType = napi_undefined;
    napi_typeof(env, argv[PARAM0], &valueType);
    if (valueType != napi_number) {
        NAPI_ASSERT(env, false, "Play: parameter 0 must be a number (SystemSoundType)");
    }

    napi_get_value_int32(env, argv[PARAM0], reinterpret_cast<int32_t*>(&asyncContext->systemSoundType));

    napi_value resource = nullptr;
    napi_create_string_utf8(env, "Play", NAPI_AUTO_LENGTH, &resource);
    status = napi_create_async_work(env, nullptr, resource, AsyncPlay,
        PlayAsyncCallbackComplete, static_cast<void*>(asyncContext.get()), &asyncContext->work);

    if (status != napi_ok) {
        napi_get_undefined(env, &result);
    } else {
        napi_queue_async_work(env, asyncContext->work);
        asyncContext.release();
    }

    return result;
}

void SystemSoundPlayerNapi::AsyncPlay(napi_env env, void *data)
{
    SystemSoundPlayerAsyncContext *context = static_cast<SystemSoundPlayerAsyncContext *>(data);
    auto obj = reinterpret_cast<SystemSoundPlayerNapi *>(context->objectInfo);
    ObjectRefMap objectGuard(obj);
    auto *napiSystemSoundPlayer = objectGuard.GetPtr();

    if (napiSystemSoundPlayer == nullptr || napiSystemSoundPlayer->systemSoundPlayer_ == nullptr) {
        MEDIA_LOGE("The system sound player is nullptr!");
        context->status = MSERR_INVALID_STATE;
        return;
    }

    napiSystemSoundPlayer->systemSoundPlayer_->Play(static_cast<SystemSoundType>(context->systemSoundType));
    context->status = MSERR_OK;
}

void SystemSoundPlayerNapi::PlayAsyncCallbackComplete(napi_env env, napi_status status, void *data)
{
    SystemSoundPlayerAsyncContext *context = static_cast<SystemSoundPlayerAsyncContext *>(data);
    napi_value result = nullptr;
    napi_value callback = nullptr;

    napi_value streamIDValue = nullptr;
    napi_create_int32(env, context->streamID, &streamIDValue);
    napi_value jsError = nullptr;
    napi_get_undefined(env, &jsError);
    napi_get_reference_value(env, context->callbackRef, &callback);
    napi_call_function(env, nullptr, callback, ARGS_TWO, &jsError, &result);
    napi_delete_reference(env, context->callbackRef);
}

napi_value SystemSoundPlayerNapi::Release(napi_env env, napi_callback_info info)
{
    napi_status status;
    napi_value result = nullptr;
    size_t argc = ARGS_ONE;
    napi_value argv[ARGS_ONE] = {0};
    napi_value thisVar = nullptr;
    const int32_t refCount = 1;

    status = napi_get_cb_info(env, info, &argc, argv, &thisVar, nullptr);
    napi_get_undefined(env, &result);
    if (status != napi_ok || thisVar == nullptr) {
        MEDIA_LOGE("Release: Failed to retrieve details about the callback");
        return result;
    }

    NAPI_ASSERT(env, argc <= ARGS_ONE, "Release: requires 1 parameter maximum");
    std::unique_ptr<SystemSoundPlayerAsyncContext> asyncContext = std::make_unique<SystemSoundPlayerAsyncContext>();
    status = napi_unwrap(env, thisVar, reinterpret_cast<void**>(&asyncContext->objectInfo));
    if (status == napi_ok && asyncContext->objectInfo != nullptr) {
        if (argc == ARGS_ONE) {
            napi_valuetype valueType = napi_undefined;
            napi_typeof(env, argv[PARAM0], &valueType);
            CHECK_AND_RETURN_RET_LOG(valueType == napi_function, result,
                "Release: the param type is not napi_function");
            napi_create_reference(env, argv[PARAM0], refCount, &asyncContext->callbackRef);
        } else {
            napi_create_promise(env, &asyncContext->deferred, &result);
        }

        napi_value resource = nullptr;
        napi_create_string_utf8(env, "Release", NAPI_AUTO_LENGTH, &resource);
        status = napi_create_async_work(env, nullptr, resource, AsyncRelease,
            CommonAsyncCallbackComplete, static_cast<void*>(asyncContext.get()), &asyncContext->work);
        if (status != napi_ok) {
            MEDIA_LOGE("Release: Failed to create async work");
            napi_get_undefined(env, &result);
        } else {
            napi_queue_async_work(env, asyncContext->work);
            asyncContext.release();
        }
    }

    return result;
}

void SystemSoundPlayerNapi::AsyncRelease(napi_env env, void *data)
{
    SystemSoundPlayerAsyncContext *context = static_cast<SystemSoundPlayerAsyncContext *>(data);
    auto obj = reinterpret_cast<SystemSoundPlayerNapi *>(context->objectInfo);
    ObjectRefMap objectGuard(obj);
    auto *napiSystemSoundPlayer = objectGuard.GetPtr();
    if (napiSystemSoundPlayer == nullptr || napiSystemSoundPlayer->systemSoundPlayer_ == nullptr) {
        MEDIA_LOGE("The system sound player is nullptr!");
        context->status = MSERR_INVALID_STATE;
        return;
    }

    napiSystemSoundPlayer->systemSoundPlayer_->Release();
    context->status = MSERR_OK;
}

void SystemSoundPlayerNapi::CommonAsyncCallbackComplete(napi_env env, napi_status status, void* data)
{
    auto context = static_cast<SystemSoundPlayerAsyncContext *>(data);
    napi_value callback = nullptr;
    napi_value retVal = nullptr;
    napi_value result[2] = {};

    napi_get_undefined(env, &result[PARAM1]);
    if (!context->status) {
        napi_get_undefined(env, &result[PARAM0]);
    } else {
        napi_value message = nullptr;
        napi_create_string_utf8(env, "Error: Operation is not supported or failed", NAPI_AUTO_LENGTH, &message);
        napi_create_error(env, nullptr, message, &result[PARAM0]);
    }

    if (context->deferred) {
        if (!context->status) {
            napi_resolve_deferred(env, context->deferred, result[PARAM1]);
        } else {
            napi_reject_deferred(env, context->deferred, result[PARAM0]);
        }
    } else {
        napi_get_reference_value(env, context->callbackRef, &callback);
        napi_call_function(env, nullptr, callback, ARGS_TWO, result, &retVal);
        napi_delete_reference(env, context->callbackRef);
    }
    napi_delete_async_work(env, context->work);

    delete context;
    context = nullptr;
}

napi_value SystemSoundPlayerNapi::Unload(napi_env env, napi_callback_info info)
{
    napi_status status;
    napi_value result = nullptr;
    napi_value resource = nullptr;
    size_t argc = ARGS_ONE;
    napi_value argv[ARGS_TWO] = {0};
    napi_value thisVar = nullptr;

    status = napi_get_cb_info(env, info, &argc, argv, &thisVar, nullptr);
    napi_get_undefined(env, &result);
    if (status != napi_ok || thisVar == nullptr) {
        MEDIA_LOGE("Unload: Failed to retrieve details about the callback");
        return result;
    }

    NAPI_ASSERT(env, argc == ARGS_ONE, "Unload: requires exactly 1 parameter");

    std::unique_ptr<SystemSoundPlayerAsyncContext> asyncContext =
        std::make_unique<SystemSoundPlayerAsyncContext>();

    status = napi_unwrap(env, thisVar, reinterpret_cast<void**>(&asyncContext->objectInfo));
    if (status != napi_ok || asyncContext->objectInfo == nullptr) {
        MEDIA_LOGE("Unload: Failed to unwrap object info");
        return result;
    }

    napi_valuetype valueType = napi_undefined;
    napi_typeof(env, argv[PARAM0], &valueType);
    if (valueType != napi_number) {
        NAPI_ASSERT(env, false, "Unload: the parameter type must be number (SystemSoundType)");
    }

    int32_t soundTypeValue = 0;
    napi_get_value_int32(env, argv[PARAM0], &soundTypeValue);
    asyncContext->systemSoundType = static_cast<SystemSoundType>(soundTypeValue);

    napi_create_promise(env, &asyncContext->deferred, &result);

    napi_create_string_utf8(env, "Unload", NAPI_AUTO_LENGTH, &resource);

    status = napi_create_async_work(env, nullptr, resource, AsyncUnload,
        CommonAsyncCallbackComplete, static_cast<void*>(asyncContext.get()), &asyncContext->work);
    if (status != napi_ok) {
        MEDIA_LOGE("Unload: Failed to create async work");
        napi_get_undefined(env, &result);
    } else {
        napi_queue_async_work(env, asyncContext->work);
        asyncContext.release();
    }

    return result;
}

void SystemSoundPlayerNapi::AsyncUnload(napi_env env, void *data)
{
    SystemSoundPlayerAsyncContext *context =
        static_cast<SystemSoundPlayerAsyncContext*>(data);

    auto obj = reinterpret_cast<SystemSoundPlayerNapi*>(context->objectInfo);
    ObjectRefMap objectGuard(obj);
    auto *napiSystemSoundPlayer = objectGuard.GetPtr();

    if (napiSystemSoundPlayer == nullptr ||
        napiSystemSoundPlayer->systemSoundPlayer_ == nullptr) {
        MEDIA_LOGE("Unload: The system sound player is nullptr!");
        context->status = MSERR_INVALID_STATE;
        return;
    }

    napiSystemSoundPlayer->systemSoundPlayer_->Unload(static_cast<SystemSoundType>(context->systemSoundType));
}
} // namespace Media
} // namespace OHOS