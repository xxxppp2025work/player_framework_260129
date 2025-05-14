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
#ifndef SOUNDPOOL_UNITTEST_H
#define SOUNDPOOL_UNITTEST_H

#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "soundpool.h"

namespace OHOS {
namespace Media {
class SoundPoolUnittest : public testing::Test {
public:
    // SetUpTestCase: Called before all test cases
    static void SetUpTestCase(void);
    // TearDownTestCase: Called after all test case
    static void TearDownTestCase(void);
    // SetUp: Called before each test cases
    void SetUp(void);
    // TearDown: Called after each test cases
    void TearDown(void);

protected:
    std::shared_ptr<SoundPool> soundPool_ = nullptr;
};
class MockSoundIDManager : public SoundIDManager {
public:
    MOCK_METHOD(int32_t, Load, (std::string url, int32_t apiVersion), ());
    MOCK_METHOD(int32_t, Load, (int32_t fd, int64_t offset, int64_t length, int32_t apiVersion), ());
    MOCK_METHOD(int32_t, DoLoad, (int32_t soundID), ());
    MOCK_METHOD(int32_t, DoParser, (), ());
    MOCK_METHOD(int32_t, Unload, (int32_t soundID), ());
    MOCK_METHOD(int32_t, SetCallback, (const std::shared_ptr<ISoundPoolCallback> &callback), ());
    MOCK_METHOD(std::shared_ptr<SoundParser>, FindSoundParser, (int32_t soundID), (const));
};
class MockSoundParser : public SoundParser {
public:
    MockSoundParser(int32_t soundID, std::string url):SoundParser(soundID, url){}
    ~MockSoundParser() = default;
    MOCK_METHOD(bool, IsSoundParserCompleted, (), (const));
};
class MockStream : public Stream {
public:
    MOCK_METHOD(int32_t, SetPriority, (const int32_t priority), ());
};
class MockParallelStreamManager : public ParallelStreamManager {
public:
    MockParallelStreamManager(int32_t maxStreams,
        AudioStandard::AudioRendererInfo audioRenderInfo):ParallelStreamManager(maxStreams, audioRenderInfo){}
    MOCK_METHOD(std::shared_ptr<Stream>, FindStreamLock, (const int32_t streamId), ());
    MOCK_METHOD(int32_t, SetFrameWriteCallback, (const std::shared_ptr<ISoundPoolFrameWriteCallback> &callback), ());
};
}  // namespace Media
}  // namespace OHOS
#endif
