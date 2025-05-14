/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef RINGTONE_PLAYER_UNITTEST_H
#define RINGTONE_PLAYER_UNITTEST_H
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <timestamp.h>
#include "ringtone_player_impl.h"
#include "context_impl.h"
#include "tone_attrs.h"

namespace OHOS {
namespace Media {

class RingtonePlayerUnittest : public testing::Test {
public:
    static void SetUpTestCase(void);
    static void TearDownTestCase(void);
    void SetUp();
    void TearDown();
};
class MockAudioRenderer : public AudioStandard::AudioRenderer {
public:
    MOCK_METHOD(void, SetAudioPrivacyType, (AudioStandard::AudioPrivacyType privacyType), (override));
    MOCK_METHOD(AudioStandard::AudioPrivacyType, GetAudioPrivacyType, (), (override));
    MOCK_METHOD(int32_t, SetParams, (const AudioStandard::AudioRendererParams params), (override));
    MOCK_METHOD(int32_t, SetRendererCallback,
        (const std::shared_ptr<AudioStandard::AudioRendererCallback> &callback), (override));
    MOCK_METHOD(int32_t, GetParams, (AudioStandard::AudioRendererParams &params), (const, override));
    MOCK_METHOD(int32_t, GetRendererInfo, (AudioStandard::AudioRendererInfo &rendererInfo), (const, override));
    MOCK_METHOD(int32_t, GetStreamInfo, (AudioStandard::AudioStreamInfo &streamInfo), (const, override));
    MOCK_METHOD(bool, Start, (AudioStandard::StateChangeCmdType cmdType), (override));
    MOCK_METHOD(int32_t, Write, (uint8_t *buffer, size_t bufferSize), (override));
    MOCK_METHOD(int32_t, Write,
        (uint8_t *pcmBuffer, size_t pcmBufferSize, uint8_t *metaBuffer, size_t metaBufferSize), (override));
    MOCK_METHOD(AudioStandard::RendererState, GetStatus, (), (const, override));
    MOCK_METHOD(bool, GetAudioTime,
        (AudioStandard::Timestamp &timestamp, AudioStandard::Timestamp::Timestampbase base), (const, override));
    MOCK_METHOD(bool, GetAudioPosition,
        (AudioStandard::Timestamp &timestamp, AudioStandard::Timestamp::Timestampbase base), (override));
    MOCK_METHOD(int32_t, GetLatency, (uint64_t &latency), (const, override));
    MOCK_METHOD(bool, Drain, (), (const, override));
    MOCK_METHOD(bool, Flush, (), (const, override));
    MOCK_METHOD(bool, PauseTransitent, (AudioStandard::StateChangeCmdType cmdType), (override));
    MOCK_METHOD(bool, Pause, (AudioStandard::StateChangeCmdType cmdType), (override));
    MOCK_METHOD(bool, Stop, (), (override));
    MOCK_METHOD(int32_t, GetBufferSize, (size_t &bufferSize), (const, override));
    MOCK_METHOD(int32_t, GetAudioStreamId, (uint32_t &sessionID), (const, override));
    MOCK_METHOD(int32_t, GetFrameCount, (uint32_t &frameCount), (const, override));
    MOCK_METHOD(int32_t, SetAudioRendererDesc, (AudioStandard::AudioRendererDesc audioRendererDesc), (override));
    MOCK_METHOD(int32_t, SetStreamType, (AudioStandard::AudioStreamType audioStreamType), (override));
    MOCK_METHOD(int32_t, SetVolume, (float volume), (const, override));
    MOCK_METHOD(int32_t, SetVolumeMode, (int32_t mode), (override));
    MOCK_METHOD(float, GetVolume, (), (const, override));
    MOCK_METHOD(int32_t, SetRenderRate, (AudioStandard::AudioRendererRate renderRate), (const, override));
    MOCK_METHOD(AudioStandard::AudioRendererRate, GetRenderRate, (), (const, override));
    MOCK_METHOD(int32_t, SetRendererSamplingRate, (uint32_t sampleRate), (const, override));
    MOCK_METHOD(uint32_t, GetRendererSamplingRate, (), (const, override));
    MOCK_METHOD(int32_t, SetRendererPositionCallback, (int64_t markPosition,
        const std::shared_ptr<AudioStandard::RendererPositionCallback> &callback), (override));
    MOCK_METHOD(void, UnsetRendererPositionCallback, (), (override));
    MOCK_METHOD(void, SetPreferredFrameSize, (int32_t frameSize), (override));
    MOCK_METHOD(int32_t, SetRendererPeriodPositionCallback, (int64_t frameNumber,
        const std::shared_ptr<AudioStandard::RendererPeriodPositionCallback> &callback), (override));
    MOCK_METHOD(void, UnsetRendererPeriodPositionCallback, (), (override));
    MOCK_METHOD(int32_t, SetBufferDuration, (uint64_t bufferDuration), (const, override));
    MOCK_METHOD(int32_t, SetRenderMode, (AudioStandard::AudioRenderMode renderMode), (override));
    MOCK_METHOD(AudioStandard::AudioRenderMode, GetRenderMode, (), (const, override));
    MOCK_METHOD(int32_t, SetRendererWriteCallback,
        (const std::shared_ptr<AudioStandard::AudioRendererWriteCallback> &callback), (override));
    MOCK_METHOD(int32_t, SetRendererFirstFrameWritingCallback,
        (const std::shared_ptr<AudioStandard::AudioRendererFirstFrameWritingCallback> &callback), (override));
    MOCK_METHOD(int32_t, GetBufferDesc, (AudioStandard::BufferDesc &bufDesc), (override));
    MOCK_METHOD(int32_t, Enqueue, (const AudioStandard::BufferDesc &bufDesc), (override));
    MOCK_METHOD(int32_t, Clear, (), (const, override));
    MOCK_METHOD(int32_t, GetBufQueueState, (AudioStandard::BufferQueueState &bufState), (const, override));
    MOCK_METHOD(void, SetInterruptMode, (AudioStandard::InterruptMode mode), (override));
    MOCK_METHOD(int32_t, SetParallelPlayFlag, (bool parallelPlayFlag), (override));
    MOCK_METHOD(int32_t, SetLowPowerVolume, (float volume), (const, override));
    MOCK_METHOD(float, GetLowPowerVolume, (), (const, override));
    MOCK_METHOD(int32_t, SetOffloadAllowed, (bool isAllowed), (override));
    MOCK_METHOD(int32_t, SetOffloadMode, (int32_t state, bool isAppBack), (const, override));
    MOCK_METHOD(int32_t, UnsetOffloadMode, (), (const, override));
    MOCK_METHOD(float, GetSingleStreamVolume, (), (const, override));
    MOCK_METHOD(float, GetMinStreamVolume, (), (const, override));
    MOCK_METHOD(float, GetMaxStreamVolume, (), (const, override));
    MOCK_METHOD(uint32_t, GetUnderflowCount, (), (const, override));
    MOCK_METHOD(int32_t, GetCurrentOutputDevices, (AudioStandard::AudioDeviceDescriptor &deviceInfo),
        (const, override));
    MOCK_METHOD(AudioStandard::AudioEffectMode, GetAudioEffectMode, (), (const, override));
    MOCK_METHOD(int64_t, GetFramesWritten, (), (const, override));
    MOCK_METHOD(int32_t, SetAudioEffectMode, (AudioStandard::AudioEffectMode effectMode), (const, override));
    MOCK_METHOD(void, SetAudioRendererErrorCallback,
        (std::shared_ptr<AudioStandard::AudioRendererErrorCallback> errorCallback), (override));
    MOCK_METHOD(int32_t, RegisterOutputDeviceChangeWithInfoCallback,
        (const std::shared_ptr<AudioStandard::AudioRendererOutputDeviceChangeCallback> &callback), (override));
    MOCK_METHOD(int32_t, UnregisterOutputDeviceChangeWithInfoCallback,
        (const std::shared_ptr<AudioStandard::AudioRendererOutputDeviceChangeCallback> &callback), (override));
    MOCK_METHOD(int32_t, UnregisterOutputDeviceChangeWithInfoCallback, (), (override));
    MOCK_METHOD(int32_t, RegisterAudioPolicyServerDiedCb, (const int32_t clientPid,
        const std::shared_ptr<AudioStandard::AudioRendererPolicyServiceDiedCallback> &callback), (override));
    MOCK_METHOD(int32_t, UnregisterAudioPolicyServerDiedCb, (const int32_t clientPid), (override));
    MOCK_METHOD(int32_t, SetChannelBlendMode, (AudioStandard::ChannelBlendMode blendMode), (override));
    MOCK_METHOD(int32_t, SetVolumeWithRamp, (float volume, int32_t duration), (override));
    MOCK_METHOD(int32_t, SetSpeed, (float speed), (override));
    MOCK_METHOD(int32_t, SetPitch, (float pitch), (override));
    MOCK_METHOD(float, GetSpeed, (), (override));
    MOCK_METHOD(bool, IsFastRenderer, (), (override));
    MOCK_METHOD(void, SetSilentModeAndMixWithOthers, (bool on), (override));
    MOCK_METHOD(bool, GetSilentModeAndMixWithOthers, (), (override));
    MOCK_METHOD(void, EnableVoiceModemCommunicationStartStream, (bool enable), (override));
    MOCK_METHOD(bool, IsNoStreamRenderer, (), (const, override));
    MOCK_METHOD(int32_t, GetAudioTimestampInfo,
        (AudioStandard::Timestamp &timestamp, AudioStandard::Timestamp::Timestampbase base), (const, override));
    MOCK_METHOD(bool, Release, (), (override));
};
class MockAudioHapticPlayer : public AudioHapticPlayer {
    MOCK_METHOD(bool, IsMuted, (const AudioHapticType &audioHapticType), (const, override));
    MOCK_METHOD(int32_t, Prepare, (), (override));
    MOCK_METHOD(int32_t, Start, (), (override));
    MOCK_METHOD(int32_t, Stop, (), (override));
    MOCK_METHOD(int32_t, Release, (), (override));
    MOCK_METHOD(int32_t, SetVolume, (float volume), (override));
    MOCK_METHOD(int32_t, SetHapticIntensity, (float intensity), (override));
    MOCK_METHOD(int32_t, SetLoop, (bool loop), (override));
    MOCK_METHOD(int32_t, SetAudioHapticPlayerCallback,
        (const std::shared_ptr<AudioHapticPlayerCallback> &playerCallback), (override));
    MOCK_METHOD(int32_t, GetAudioCurrentTime, (), (override));
    MOCK_METHOD(HapticsMode, GetHapticsMode, (), (const, override));
    MOCK_METHOD(void, SetHapticsMode, (HapticsMode hapticsMode), (override));
};
class MockAudioHapticManager : public AudioHapticManager {
    ~MockAudioHapticManager() = default;
    MOCK_METHOD(int32_t, RegisterSource, (const std::string &audioUri, const std::string &hapticUri), ());
    MOCK_METHOD(int32_t, RegisterSourceWithEffectId, (const std::string &audioUri, const std::string &effectId), ());
    MOCK_METHOD(int32_t, UnregisterSource, (const int32_t &sourceID), ());
    MOCK_METHOD(int32_t, SetAudioLatencyMode, (const int32_t &sourceID, const AudioLatencyMode &latencyMode), ());
    MOCK_METHOD(int32_t, SetStreamUsage,
        (const int32_t &sourceID, const AudioStandard::StreamUsage &streamUsage), ());
    MOCK_METHOD(std::shared_ptr<AudioHapticPlayer>, CreatePlayer, (const int32_t &sourceID,
        const AudioHapticPlayerOptions &audioHapticPlayerOptions), ());
};

class MockContext : public OHOS::AbilityRuntime::Context {
    MockContext() = default;
    ~MockContext()  = default;
    MOCK_METHOD(std::string, GetBundleName, (), (const));
    MOCK_METHOD(std::shared_ptr<Context>, CreateBundleContext, (const std::string &bundleName), (override));
#ifdef SUPPORT_GRAPHICS
    MOCK_METHOD(std::shared_ptr<Context>, CreateDisplayContext, (uint64_t displayId), (override));
#endif
    MOCK_METHOD(std::shared_ptr<AppExecFwk::ApplicationInfo>, GetApplicationInfo, (), (const, override));
    MOCK_METHOD(std::shared_ptr<Global::Resource::ResourceManager>, GetResourceManager, (), (const, override));
    MOCK_METHOD(std::string, GetBundleCodePath, (), (const, override));
    MOCK_METHOD(std::shared_ptr<AppExecFwk::HapModuleInfo>, GetHapModuleInfo, (), (const, override));
    MOCK_METHOD(std::string, GetBundleCodeDir, (), (override));
    MOCK_METHOD(std::string, GetCacheDir, (), (override));
    MOCK_METHOD(std::string, GetTempDir, (), (override));
    MOCK_METHOD(std::string, GetFilesDir, (), (override));
    MOCK_METHOD(std::string, GetResourceDir, (), (override));
    MOCK_METHOD(bool, IsUpdatingConfigurations, (), (override));
    MOCK_METHOD(bool, PrintDrawnCompleted, (), (override));
    MOCK_METHOD(std::string, GetDatabaseDir, (), (override));
    MOCK_METHOD(int32_t, GetSystemDatabaseDir,
        (const std::string &groupId, bool checkExist, std::string &databaseDir), (override));
    MOCK_METHOD(std::string, GetPreferencesDir, (), (override));
    MOCK_METHOD(int32_t, GetSystemPreferencesDir,
        (const std::string &groupId, bool checkExist, std::string &preferencesDir), (override));
    MOCK_METHOD(std::string, GetGroupDir, (std::string groupId), (override));
    MOCK_METHOD(std::string, GetDistributedFilesDir, (), (override));
    MOCK_METHOD(std::string, GetCloudFileDir, (), (override));
    MOCK_METHOD(sptr<IRemoteObject>, GetToken, (), (override));
    MOCK_METHOD(void, SetToken, (const sptr<IRemoteObject> &token), (override));
    MOCK_METHOD(void, SwitchArea, (int mode), (override));
    MOCK_METHOD(std::shared_ptr<Context>, CreateModuleContext, (const std::string &moduleName), (override));
    MOCK_METHOD(std::shared_ptr<Context>, CreateModuleContext,
        (const std::string &bundleName, const std::string &moduleName), (override));
    MOCK_METHOD(std::shared_ptr<Global::Resource::ResourceManager>, CreateModuleResourceManager,
        (const std::string &bundleName, const std::string &moduleName), (override));
    MOCK_METHOD(int32_t, CreateSystemHspModuleResourceManager, (const std::string &bundleName,
        const std::string &moduleName, std::shared_ptr<Global::Resource::ResourceManager> &resourceManager), ());
    MOCK_METHOD(int32_t, CreateHspModuleResourceManager, (const std::string &bundleName,
        const std::string &moduleName, std::shared_ptr<Global::Resource::ResourceManager> &resourceManager), ());
    MOCK_METHOD(int, GetArea, (), (override));
    MOCK_METHOD(std::string, GetProcessName, (), (override));
    MOCK_METHOD(std::shared_ptr<AppExecFwk::Configuration>, GetConfiguration, (), (const, override));
    MOCK_METHOD(std::string, GetBaseDir, (), (const, override));
    MOCK_METHOD(Global::Resource::DeviceType, GetDeviceType, (), (const, override));
    MOCK_METHOD(std::shared_ptr<Context>, CreateAreaModeContext, (int areaMode), (override));
};
class MockSystemSoundManagerImpl : public SystemSoundManagerImpl {
public:
    MOCK_METHOD(int32_t, SetRingerMode, (const AudioStandard::AudioRingerMode &ringerMode), ());
    // MOCK_METHOD(AudioStandard::AudioRingerMode, GetRingerMode, (), (const, ));
    MOCK_METHOD(std::string, GetDefaultRingtoneUri, (RingtoneType ringtoneType), ());
    MOCK_METHOD(std::string, GetDefaultSystemToneUri, (SystemToneType systemToneType), ());

    MOCK_METHOD(int32_t, SetRingtoneUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &uri, RingtoneType ringtoneType), ());
    MOCK_METHOD(std::string, GetRingtoneUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        RingtoneType ringtoneType), ());
    MOCK_METHOD(std::shared_ptr<RingtonePlayer>, GetRingtonePlayer,
        (const std::shared_ptr<AbilityRuntime::Context> &context, RingtoneType ringtoneType), ());
    MOCK_METHOD(std::shared_ptr<RingtonePlayer>, GetSpecificRingTonePlayer,(const std::shared_ptr
        <AbilityRuntime::Context> &context, const RingtoneType ringtoneType, std::string &ringtoneUri), ());

    MOCK_METHOD(int32_t, SetSystemToneUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &uri, SystemToneType systemToneType), ());
    MOCK_METHOD(std::string, GetSystemToneUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        SystemToneType systemToneType), ());
    MOCK_METHOD(std::shared_ptr<SystemTonePlayer>, GetSystemTonePlayer,
        (const std::shared_ptr<AbilityRuntime::Context> &context, SystemToneType systemToneType), ());

    MOCK_METHOD(std::shared_ptr<ToneAttrs>, GetDefaultRingtoneAttrs,
        (const std::shared_ptr<AbilityRuntime::Context> &context, RingtoneType ringtoneType), ());
    MOCK_METHOD(std::vector<std::shared_ptr<ToneAttrs>>, GetRingtoneAttrList,
        (const std::shared_ptr<AbilityRuntime::Context> &context, RingtoneType ringtoneType), ());
    MOCK_METHOD(std::shared_ptr<ToneAttrs>, GetDefaultSystemToneAttrs,
        (const std::shared_ptr<AbilityRuntime::Context> &context, SystemToneType systemToneType), ());
    MOCK_METHOD(std::vector<std::shared_ptr<ToneAttrs>>, GetSystemToneAttrList,
        (const std::shared_ptr<AbilityRuntime::Context> &context, SystemToneType systemToneType), ());
    MOCK_METHOD(std::shared_ptr<ToneAttrs>, GetDefaultAlarmToneAttrs,
        (const std::shared_ptr<AbilityRuntime::Context> &context), ());
    MOCK_METHOD(std::vector<std::shared_ptr<ToneAttrs>>, GetAlarmToneAttrList,
        (const std::shared_ptr<AbilityRuntime::Context> &context), ());
    MOCK_METHOD(std::string, GetAlarmToneUri, (const std::shared_ptr<AbilityRuntime::Context> &context), ());
    MOCK_METHOD(int32_t, SetAlarmToneUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &uri), ());
    MOCK_METHOD(int32_t, OpenAlarmTone, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &uri), ());
    MOCK_METHOD(int32_t, Close, (const int32_t &fd), ());
    MOCK_METHOD(std::string, AddCustomizedToneByExternalUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::shared_ptr<ToneAttrs> &toneAttrs, const std::string &externalUri), ());
    MOCK_METHOD(std::string, AddCustomizedToneByFd, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::shared_ptr<ToneAttrs> &toneAttrs, const int32_t &fd), ());
    MOCK_METHOD(std::string, AddCustomizedToneByFdAndOffset, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::shared_ptr<ToneAttrs> &toneAttrs, const int32_t &fd, const int32_t &offset, const int32_t &length),
        ());
    MOCK_METHOD(int32_t, RemoveCustomizedTone, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &uri), ());

    MOCK_METHOD(int32_t, GetToneHapticsSettings, (const std::shared_ptr<AbilityRuntime::Context> &context,
        ToneHapticsType toneHapticsType, ToneHapticsSettings &settings), ());
    MOCK_METHOD(int32_t, SetToneHapticsSettings, (const std::shared_ptr<AbilityRuntime::Context> &context,
        ToneHapticsType toneHapticsType, const ToneHapticsSettings &settings), ());
    MOCK_METHOD(int32_t, GetToneHapticsList, (const std::shared_ptr<AbilityRuntime::Context> &context,
        bool isSynced, std::vector<std::shared_ptr<ToneHapticsAttrs>> &toneHapticsAttrsArray), ());
    MOCK_METHOD(int32_t, GetHapticsAttrsSyncedWithTone, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &toneUri, std::shared_ptr<ToneHapticsAttrs> &toneHapticsAttrs), ());
    MOCK_METHOD(int32_t, OpenToneHaptics, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &hapticsUri), ());
    MOCK_METHOD(std::string, GetRingtoneTitle, (const std::string &ringtoneUri), ());
    MOCK_METHOD(std::string, GetRingtoneUri, (const DatabaseTool &databaseTool, RingtoneType ringtoneType), ());
    MOCK_METHOD(std::string, GetSystemToneUri, (const DatabaseTool &databaseTool, SystemToneType systemToneType), ());
    MOCK_METHOD(std::string, OpenAudioUri, (const DatabaseTool &databaseTool, const std::string &audioUri), ());
    MOCK_METHOD(std::string, OpenHapticsUri, (const DatabaseTool &databaseTool, const std::string &hapticsUri), ());
    MOCK_METHOD(std::string, GetHapticsUriByStyle, (const DatabaseTool &databaseTool,
        const std::string &standardHapticsUri, HapticsStyle hapticsStyle), ());
    MOCK_METHOD(int32_t, GetToneHapticsSettings, (const DatabaseTool &databaseTool, const std::string &toneUri,
        ToneHapticsType toneHapticsType, ToneHapticsSettings &settings), ());
    MOCK_METHOD(int32_t, GetHapticsAttrsSyncedWithTone, (const std::string &toneUri,
        std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        std::shared_ptr<ToneHapticsAttrs> &toneHapticsAttrs), ());
    MOCK_METHOD(int32_t, SetToneHapticsSettings, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        const std::string &toneUri, ToneHapticsType toneHapticsType, const ToneHapticsSettings &settings), ());
    MOCK_METHOD(bool, CheckVibrateSwitchStatus, (), ());
    MOCK_METHOD(int32_t, OpenToneUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        const std::string &uri, int32_t toneType), ());
private:
    MOCK_METHOD(void, InitDefaultUriMap, (), ());
    MOCK_METHOD(void, InitDefaultRingtoneUriMap, (const std::string &ringtoneJsonPath), ());
    MOCK_METHOD(void, InitDefaultSystemToneUriMap, (const std::string &systemToneJsonPath), ());
    MOCK_METHOD(void, InitDefaultToneHapticsMap, (), ());
    MOCK_METHOD(void, ReadDefaultToneHaptics, (const char *paramName, ToneHapticsType toneHapticsType), ());
    MOCK_METHOD(std::string, GetFullPath, (const std::string &originalUri), ());
    MOCK_METHOD(std::string, GetJsonValue, (const std::string &jsonPath), ());
    MOCK_METHOD(std::string, OpenCustomAudioUri, (const std::string &customAudioUri), ());
    MOCK_METHOD(int32_t, AddCustomizedTone, (const std::shared_ptr<DataShare::DataShareHelper> &dataShareHelper,
        const std::shared_ptr<ToneAttrs> &toneAttrs), ());
    MOCK_METHOD(int32_t, WriteUriToDatabase, (const std::string &key, const std::string &uri), ());
    MOCK_METHOD(std::string, GetUriFromDatabase, (const std::string &key), ());
    MOCK_METHOD(std::string, GetKeyForDatabase, (const std::string &systemSoundType, int32_t type), ());
    // MOCK_METHOD(void, InitRingerMode, (void), ());
    MOCK_METHOD(void, GetCustomizedTone, (const std::shared_ptr<ToneAttrs> &toneAttrs), ());
    MOCK_METHOD(void, InitMap, (), ());
    MOCK_METHOD(std::string, GetRingtoneUriByType, (const DatabaseTool &databaseTool, const std::string &type), ());
    MOCK_METHOD(std::string, GetPresetRingToneUriByType, (const DatabaseTool &databaseTool,
        const std::string &type), ());
    MOCK_METHOD(int32_t, SetNoRingToneUri, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        RingtoneType ringtoneType), ());
    MOCK_METHOD(int32_t, RemoveSourceTypeForRingTone, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        RingtoneType ringtoneType, SourceType sourceType), ());
    MOCK_METHOD(int32_t, UpdateRingtoneUri, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        const int32_t &toneId, RingtoneType ringtoneType, const int32_t &num), ());
    MOCK_METHOD(std::string, GetShotToneUriByType, (const DatabaseTool &databaseTool, const std::string &type), ());
    MOCK_METHOD(std::string, GetNotificationToneUriByType, (const DatabaseTool &databaseTool), ());
    MOCK_METHOD(std::string, GetPresetShotToneUriByType, (const DatabaseTool &databaseTool,
        const std::string &type), ());
    MOCK_METHOD(std::string, GetPresetNotificationToneUri, (const DatabaseTool &databaseTool), ());
    MOCK_METHOD(int32_t, UpdateShotToneUri, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        const int32_t &toneId, SystemToneType systemToneType, const int32_t &num), ());
    MOCK_METHOD(int32_t, UpdateNotificatioToneUri, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        const int32_t &toneId), ());
    MOCK_METHOD(int32_t, SetNoSystemToneUri, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        SystemToneType systemToneType), ());
    MOCK_METHOD(int32_t, RemoveSourceTypeForSystemTone, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        SystemToneType systemToneType, SourceType sourceType), ());
    MOCK_METHOD(bool, ConvertToRingtoneType, (ToneHapticsType toneHapticsType, RingtoneType &ringtoneType), ());
    MOCK_METHOD(bool, ConvertToSystemToneType, (ToneHapticsType toneHapticsType, SystemToneType &systemToneType), ());
    MOCK_METHOD(std::string, ConvertToHapticsFileName, (const std::string &fileName), ());
    MOCK_METHOD(ToneHapticsMode, IntToToneHapticsMode, (int32_t value), ());
    MOCK_METHOD(std::string, GetCurrentToneUri, (const std::shared_ptr<AbilityRuntime::Context> &context,
        ToneHapticsType toneHapticsType), ());
    MOCK_METHOD(std::string, GetCurrentToneUri,
        (const DatabaseTool &databaseTool, ToneHapticsType toneHapticsType), ());
    MOCK_METHOD(std::unique_ptr<SimcardSettingAsset>, GetSimcardSettingAssetByToneHapticsType,
        (const DatabaseTool &databaseTool, ToneHapticsType toneHapticsType), ());
    MOCK_METHOD(std::string, GetToneSyncedHapticsUri,
        (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper, const std::string &toneUri), ());
    MOCK_METHOD(std::string, GetDefaultNonSyncedHapticsUri,
        (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper, ToneHapticsType toneHapticsType), ());
    MOCK_METHOD(std::string, GetFirstNonSyncedHapticsUri, (), ());
    MOCK_METHOD(int32_t, GetDefaultToneHapticsSettings,(std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        const std::string &currentToneUri, ToneHapticsType toneHapticsType, ToneHapticsSettings &settings), ());
    MOCK_METHOD(int32_t, UpdateToneHapticsSettings, (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper,
        const std::string &toneUri, ToneHapticsType toneHapticsType, const ToneHapticsSettings &settings), ());
    MOCK_METHOD(bool, GetVibrateTypeByStyle, (int standardVibrateType, HapticsStyle hapticsStyle,
        int &vibrateType), ());
    MOCK_METHOD(std::unique_ptr<RingtoneAsset>, IsPresetRingtone,
        (std::shared_ptr<DataShare::DataShareHelper> dataShareHelper, const std::string &toneUri), ());
    MOCK_METHOD(int, GetStandardVibrateType, (int toneType), ());
    MOCK_METHOD(bool, IsRingtoneTypeValid, (RingtoneType ringtongType), ());
    MOCK_METHOD(bool, IsSystemToneTypeValid, (SystemToneType systemToneType), ());
    MOCK_METHOD(bool, IsSystemToneType, (const std::unique_ptr<RingtoneAsset> &ringtoneAsset,
        const SystemToneType &systemToneType), ());
    MOCK_METHOD(bool, IsToneHapticsTypeValid, (ToneHapticsType toneHapticsType), ());
    MOCK_METHOD(int32_t, GetStringValue,
        (const std::string &key, std::string &value, std::string tableType), ());
    MOCK_METHOD(void, SetExtRingtoneUri, (const std::string &uri, const std::string &title,
        int32_t ringType, int32_t toneType, int32_t changedRows), ());
    MOCK_METHOD(int32_t, SetExtRingToneUri,
        (const std::string &uri, const std::string &title, int32_t toneType), ());
};
} // namespace Media
} // namespace OHOS
#endif // RINGTONE_PLAYER_UNITTEST_H
