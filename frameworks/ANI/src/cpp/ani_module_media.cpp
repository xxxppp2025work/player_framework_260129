/*
* Copyright (C) 2025 Huawei Device Co., Ltd.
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
#include "AVImageGenerator_ani.h"
#include "AVPlayer_ani.h"
#include "media_ani_utils.h"

using namespace OHOS::Media;

ANI_EXPORT ani_status ANI_Constructor(ani_vm *vm, uint32_t *result)
{
    ani_env *env;
    if (ANI_OK != vm->GetEnv(ANI_VERSION_1, &env)) {
        return (ani_status)ANI_ERROR;
    }

    static const char *staticClassName = "L@ohos/multimedia/media/media;";
    ani_class staticCls;
    if (ANI_OK != env->FindClass(staticClassName, &staticCls)) {
        ANI_ERR_LOG("Not found %{public}s", staticClassName);
        return ANI_ERROR;
    }

    std::array staticMethods = {
        ani_native_function {"createAVPlayerAsync", nullptr,
            reinterpret_cast<void *>(AVPlayerAni::Constructor)},
        ani_native_function {"createAVImageGeneratorAsync", nullptr,
            reinterpret_cast<void *>(AVImageGeneratorAni::Constructor)},
    };

    if (ANI_OK != env->Class_BindNativeMethods(staticCls, staticMethods.data(), staticMethods.size())) {
        ANI_ERR_LOG("Cannot bind native methods to %{public}s", staticClassName);
        return ANI_ERROR;
    };

    AVImageGeneratorAni::AVImageGeneratorInit(env);
    AVPlayerAni::AVPlayerAniInit(env);
    *result = ANI_VERSION_1;
    return ANI_OK;
}