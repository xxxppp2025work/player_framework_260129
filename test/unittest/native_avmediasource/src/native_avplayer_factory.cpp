/*
 * Copyright (C) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "native_avplayer_factory.h"
#include "avplayer.h"
#include "avmedia_source.h"

void* NativeAVPlayerFactory::CreateAVPlayer()
{
    return OH_AVPlayer_Create();
}

int NativeAVPlayerFactory::SetMediaSource(void* player, void* mediaSource)
{
    return OH_AVPlayer_SetMediaSource(static_cast<OH_AVPlayer*>(player), static_cast<OH_AVMediaSource*>(mediaSource));
}
