/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#define HST_LOG_TAG "DfxAgent"

#include "dfx_agent.h"
#include "common/log.h"
#include "common/media_source.h"
#include "hisysevent.h"

namespace OHOS {
namespace Media {
namespace {
    constexpr OHOS::HiviewDFX::HiLogLabel LABEL = { LOG_CORE, LOG_DOMAIN_PLAYER, "DfxAgent" };
    constexpr int64_t LAG_EVENT_THRESHOLD_MS = 500; // Lag threshold is 500 ms
    constexpr int64_t LAG_EVENT_UPPER_MS = 5000; // Lag upper threshold is 5000 ms
    constexpr int64_t SOURCE_INIT_WARNING_MS = 20;
    constexpr int64_t PAUSE_WARNING_MS = 20;
    constexpr size_t offset = 6;
    ConcurrentUidSet g_appUidSet{};
    const std::string SOURCE = "SRC";
    const std::string DEMUXER = "DEMUX";
    const std::string VIDEO_SINK = "VSINK";
    const std::string AUDIO_SINK = "ASINK";
    const std::string VIDEO_RENDERER = "VRNDR";
}

// 增加对应的event
const std::map<DfxEventType, DfxEventHandleFunc> DfxAgent::DFX_EVENT_HANDLERS_ = {
    { DfxEventType::DFX_INFO_PLAYER_VIDEO_LAG, DfxAgent::ProcessVideoLagEvent },
    { DfxEventType::DFX_INFO_PLAYER_AUDIO_LAG, DfxAgent::ProcessAudioLagEvent },
    { DfxEventType::DFX_INFO_PLAYER_STREAM_LAG, DfxAgent::ProcessStreamLagEvent },
    { DfxEventType::DFX_INFO_PLAYER_EOS_SEEK, DfxAgent::ProcessEosSeekEvent },
    { DfxEventType::DFX_INFO_PERF_REPORT, DfxAgent::ProcessPerfInfoEvent },
    { DfxEventType::DFX_INFO_DEMUXER_START_LAG, DfxAgent::ProcessDemuxerStartLagEvent },
    { DfxEventType::DFX_INFO_PLAYEBACK_CONTROL_LAG, DfxAgent::ProcessPlaybackControlLagEvent },
    { DfxEventType::DFX_INFO_PLAYEBACK_CONTROL_FREEZE, DfxAgent::ProcessPlaybackControlFreezeEvent },
    { DfxEventType::DFX_INFO_DEMUXER_INIT_LAG, DfxAgent::ProcessDemuxerInitLagEvent },
    { DfxEventType::DFX_INFO_DEMUXER_SNIFF_LAG, DfxAgent::ProcessDemuxerSniffLagEvent },
    { DfxEventType::DFX_INFO_SOURCE_LAG, DfxAgent::ProcessSourceLagEvent },
    { DfxEventType::DFX_INFO_DEMUXER_READSAMPLE, DfxAgent::ProcessDemuxerReadSampleEvent },
    { DfxEventType::DFX_INFO_DEMUXER_READSAMPLE_LAG, DfxAgent::ProcessDemuxerReadSampleLagEvent },
    { DfxEventType::DFX_INFO_AUDIODECODER_INIT_LAG, DfxAgent::ProcessAudioDecoderInitLagEvent },
    { DfxEventType::DFX_INFO_AUDIOCODEC_START_LAG, DfxAgent::ProcessAudioCodecStartLagEvent },
    { DfxEventType::DFX_INFO_AUDIOCODEC_START_FREEZE, DfxAgent::ProcessAudioCodecStartFreezeEvent },
    { DfxEventType::DFX_INFO_VIDEODECODER_INIT_LAG, DfxAgent::ProcessVideoDecoderInitLagEvent },
    { DfxEventType::DFX_INFO_VIDEODECODER_INIT_FREEZE, DfxAgent::ProcessVideoDecoderInitFreezeEvent },
    { DfxEventType::DFX_INFO_MEDIACODEC_START_LAG, DfxAgent::ProcessMediaCodecStartLagEvent },
    { DfxEventType::DFX_INFO_MEDIACODEC_START_FREEZE, DfxAgent::ProcessMediaCodecStartFreezeEvent },
    { DfxEventType::DFX_INFO_AUDIORENDER_LAG, DfxAgent::ProcessAudioRenderLagEvent },
    { DfxEventType::DFX_INFO_AUDIORENDER_FREEZE, DfxAgent::ProcessAudioRenderFreezeEvent },
    { DfxEventType::DFX_INFO_VIDEO_OUTPUT_RATE, DfxAgent::ProcessVideoOutputRateEvent },
    { DfxEventType::DFX_INFO_VIDEO_RENDER_RATE, DfxAgent::ProcessVideoRenderRateEvent },
    { DfxEventType::DFX_INFO_VIDEORENDER_LAG, DfxAgent::ProcessVideoRenderLagEvent },
    { DfxEventType::DFX_INFO_SEEK_LAG, DfxAgent::ProcessSeekLagEvent },
    { DfxEventType::DFX_INFO_SEEK_FREEZE, DfxAgent::ProcessSeekFreezeEvent },
    { DfxEventType::DFX_INFO_SETDATASOURCE, DfxAgent::ProcessSetDataSourceLagEvent },
    { DfxEventType::DFX_INFO_INNERAPI_LAG, DfxAgent::ProcessInnerAPILagEvent },
    { DfxEventType::DFX_INFO_PARAM_SETTINGS_LAG, DfxAgent::ProcessParamSettingsLagEvent },
    { DfxEventType::DFX_INFO_PARAM_SETTINGS_FREEZE, DfxAgent::ProcessParamSettingsFreezeEvent },
    { DfxEventType::DFX_INFO_PARAM_SETTINGS_FREEZE, DfxAgent::ProcessParamSettingsFreezeEvent },
    { DfxEventType::DFX_INFO_SOURCE_PLUGIN_EVENT, DfxAgent::ProcessSourcePluginEvent },
    { DfxEventType::DFX_INFO_SOURCE_PLUGIN_FREEZE, DfxAgent::ProcessSourcePluginFreezeEvent },
    { DfxEventType::DFX_INFO_DEMUXER_DTS, DfxAgent::ProcessDemuxerDtsEvent },
    { DfxEventType::DFX_INFO_PTS, DfxAgent::ProcessPtsEvent },

};

const std::unordered_map<std::string, bool> PERF_ITEM_NECESSITY = {
    { SOURCE, false },
    { DEMUXER, false },
    { VIDEO_SINK, true },
    { AUDIO_SINK, false },
    { VIDEO_RENDERER, true },
};

 
DfxAgent::DfxAgent(const std::string& groupId, const std::string& appName) : groupId_(groupId), appName_(appName)
{
    dfxTask_ = std::make_unique<Task>("OS_Ply_Dfx", groupId_, TaskType::GLOBAL, TaskPriority::NORMAL, false);
    MEDIA_LOG_I("DfxAgent create for app " PUBLIC_LOG_S, appName_.c_str());
}
 
DfxAgent::~DfxAgent()
{
    dfxTask_.reset();
}
 
void DfxAgent::SetSourceType(PlayerDfxSourceType type)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent, type] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        ptr->sourceType_ = type;
    });
}
 
void DfxAgent::SetInstanceId(const std::string& instanceId)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent, instanceId] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        ptr->instanceId_ = instanceId;
    });
}
 
void DfxAgent::OnDfxEvent(const DfxEvent &event)
{
    auto ret = DfxAgent::DFX_EVENT_HANDLERS_.find(event.type);
    FALSE_RETURN(ret != DfxAgent::DFX_EVENT_HANDLERS_.end());
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent, event, handler = ret->second] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        handler(ptr, event);
    });
}
 
void DfxAgent::ReportLagEvent(int64_t lagDuration, const std::string& eventMsg)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent, lagDuration, eventMsg] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        FALSE_RETURN(!(ptr->hasReported_));
        std::string msg = eventMsg;
        MEDIA_LOG_W("PLAYER_LAG event reported, lagDuration=" PUBLIC_LOG_D64 ", msg=" PUBLIC_LOG_S,
            lagDuration, eventMsg.c_str());
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::MULTI_MEDIA,
            "PLAYER_LAG",
            OHOS::HiviewDFX::HiSysEvent::EventType::FAULT,
            "APP_NAME", ptr->appName_,
            "INSTANCE_ID", ptr->instanceId_,
            "SOURCE_TYPE", static_cast<uint8_t>(ptr->sourceType_),
            "LAG_DURATION", static_cast<int32_t>(lagDuration),
            "MSG", msg);
        ptr->hasReported_ = true;
    });
}

void DfxAgent::ReportFreezeEvent(int64_t freezeDuration, const std::string& eventMsg)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent, freezeDuration, eventMsg] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        FALSE_RETURN(!(ptr->hasReportedFreeze_));
        std::string msg = eventMsg;
        MEDIA_LOG_W("PLAYER_FREEZE event reported, freezeDuration=" PUBLIC_LOG_D64 ", msg=" PUBLIC_LOG_S,
            freezeDuration, eventMsg.c_str());
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::MULTI_MEDIA,
            "PLAYER_FREEZE",
            OHOS::HiviewDFX::HiSysEvent::EventType::FAULT,
            "APP_NAME", ptr->appName_,
            "INSTANCE_ID", ptr->instanceId_,
            "SOURCE_TYPE", static_cast<uint8_t>(ptr->sourceType_),
            "FREEZE_DURATION", static_cast<int32_t>(freezeDuration),
            "MSG", msg);
        ptr->hasReportedFreeze_ = true;
    });
}

void DfxAgent::ReportEosSeek0Event(int32_t appUid)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    dfxTask_->SubmitJobOnce([appUid, appName = appName_] {
        FALSE_RETURN(g_appUidSet.IsAppFirstEvent(appUid));
        MEDIA_LOG_I("EOS_SEEK_0 event reported, appName = %{public}s appUid = %{public}d", appName.c_str(), appUid);
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::MULTI_MEDIA,
            "EOS_SEEK_0",
            OHOS::HiviewDFX::HiSysEvent::EventType::STATISTIC,
            "APP_NAME", appName,
            "APP_UID", appUid);
    });
}

void DfxAgent::ReportAudioRenderEvent(const AudioRenderInfo& audioInfo, const std::string& eventMsg)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent, audioInfo, eventMsg] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        FALSE_RETURN(!(ptr->hasReported_));
        std::string msg = eventMsg;
        MEDIA_LOG_W("AudioRenderInfo event reported, lagDuration=" PUBLIC_LOG_D64
            ", Sample Rate = " PUBLIC_LOG_D32
            ", Audio Channel Count =" PUBLIC_LOG_D32,
            ", msg=" PUBLIC_LOG_S,
            audioInfo.timeout, audioInfo.sampleRate, audioInfo.channelCount, eventMsg.c_str());
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::MULTI_MEDIA,
            "PLAYER_LAG",
            OHOS::HiviewDFX::HiSysEvent::EventType::FAULT,
            "APP_NAME", ptr->appName_,
            "INSTANCE_ID", ptr->instanceId_,
            "SOURCE_TYPE", static_cast<uint8_t>(ptr->sourceType_),
            "LAG_DURATION", static_cast<int32_t>(audioInfo.timeout),
            "Sample Rate", audioInfo.sampleRate,
            "Audio Channel Count", audioInfo.channelCount,
            "MSG", msg);
        ptr->hasReported_ = true;
    });
}

void DfxAgent::ReportVideoRateEvent(double rate, const std::string& eventMsg)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    dfxTask_->SubmitJobOnce([rate, eventMsg, appName = appName_] {
        std::string msg = eventMsg;
        MEDIA_LOG_I("Video rate event reported, rate = " PUBLIC_LOG_F ", msg=" PUBLIC_LOG_S,
            rate, eventMsg.c_str());
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::MULTI_MEDIA,
            "Video rate",
            OHOS::HiviewDFX::HiSysEvent::EventType::STATISTIC,
            "APP_NAME", appName,
            "Rate", rate,
            "MSG", msg);
    });
}

void DfxAgent::ReportSourcePluginEvent(SourceDfxInfo& sourceInfo, const std::string& eventMsg)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    dfxTask_->SubmitJobOnce([sourceInfo, eventMsg, appName = appName_] {
        std::string msg = eventMsg;
        MEDIA_LOG_I("sourcePluginInfo event reported, downloadBitRate=" PUBLIC_LOG_D64
            ", readBitRate = " PUBLIC_LOG_D64
            ", bufferSize =" PUBLIC_LOG_D64,
            ", msg=" PUBLIC_LOG_S,
            sourceInfo.downloadBitRate, sourceInfo.readBitRate, sourceInfo.bufferSize, eventMsg.c_str());
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::MULTI_MEDIA,
            "Source Plugin Info",
            OHOS::HiviewDFX::HiSysEvent::EventType::FAULT,
            "APP_NAME", appName,
            "downloadBitRate=", sourceInfo.downloadBitRate,
            "readBitRate=", sourceInfo.readBitRate,
            "bufferSize=", sourceInfo.bufferSize,
            "MSG", msg);
    });
}

void DfxAgent::ResetAgent()
{
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        ptr->hasReported_ = false;
        ptr->hasReportedFreeze_ = false;
    });
}

void DfxAgent::ProcessVideoLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    auto perfStr = agent->GetPerfStr(false);
    MEDIA_LOG_W("%{public}s", perfStr.c_str());
    agent->needPrintPerfLog_ = true;
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    FALSE_RETURN(lagDuration >= LAG_EVENT_THRESHOLD_MS && lagDuration <= LAG_EVENT_UPPER_MS);
    std::string msg = "lagEvent=Video ";
    agent->ReportLagEvent(lagDuration, msg + perfStr);
}
 
void DfxAgent::ProcessAudioLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    FALSE_RETURN(lagDuration >= LAG_EVENT_THRESHOLD_MS);
    std::string msg = "lagEvent=Audio";
    agent->ReportLagEvent(lagDuration, msg);
}
 
void DfxAgent::ProcessStreamLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    FALSE_RETURN(lagDuration >= LAG_EVENT_THRESHOLD_MS);
    std::string msg = "lagEvent=Stream";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessEosSeekEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t appUid = AnyCast<int32_t>(event.param);
    agent->ReportEosSeek0Event(appUid);
}

void DfxAgent::ProcessPerfInfoEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    agent->UpdateDfxInfo(event);
}

void DfxAgent::ProcessDemuxerStartLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessDemuxerStartLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessDemuxerStartLagEvent  lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=DemuxerStart";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessPlaybackControlLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessPlaybackControlLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessPlaybackControlLagEvent  lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg =
        lagDuration == PAUSE_WARNING_MS ? "lagEvent=PlayerServer Pause" : "lagEvent=PlayerServer Release/Reset/Stop";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessPlaybackControlFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessPlaybackControlFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessPlaybackControlFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "lagEvent= Pause/Release/Reset/Stop freeze";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessDemuxerInitLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessDemuxerInitLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessDemuxerInitLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=Demuxer Init";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessDemuxerSniffLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessDemuxerSniffLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessDemuxerSniffLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=Demuxer Sniff";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessSourceLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessSourceLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessSourceLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = lagDuration == SOURCE_INIT_WARNING_MS ? "lagEvent=Source Init" : "lagEvent=Source Read";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessDemuxerReadSampleEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessDemuxerReadSampleEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);

    const Format& format = AnyCast<Format>(event.param);

    int32_t trackId = -1;
    int32_t slowReadCount = 0;
    double readFrequency = 0;
    double bitrate = 0;
    format.GetIntValue(Tag::AV_PLAYER_TRACK_ID, trackId);
    format.GetIntValue(Tag::AV_PLAYER_SLOW_READ_COUNT, slowReadCount);
    format.GetDoubleValue(Tag::AV_PLAYER_READ_FREQUENCY, readFrequency);
    format.GetDoubleValue(Tag::AV_PLAYER_BITRATE, bitrate);

    MEDIA_LOG_I(
        "Track ID %{public}d: SlowReadCount=%{public}d, ReadFrequency=%{public}f Hz, Bitrate=%{public}f bps",
        trackId, slowReadCount, readFrequency, bitrate);
}

void DfxAgent::ProcessDemuxerReadSampleLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessDemuxerReadSampleLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);

    const Format& format = AnyCast<Format>(event.param);

    int32_t trackId = -1;
    int32_t lagDuration = 0;
    double sourceBitrate = 0.0;
    format.GetIntValue(Tag::AV_PLAYER_TRACK_ID, trackId);
    format.GetIntValue(Tag::AV_PLAYER_TRACK_WARN_TIMES, lagDuration);
    format.GetDoubleValue(Tag::AV_PLAYER_SOURCE_BITRATE, sourceBitrate);
    MEDIA_LOG_I("Video Source Bitrate: %{public}f bps", sourceBitrate);

    if (format.ContainKey(Tag::AV_PLAYER_VIDEO_FRAME_RATE)) {
        double videoFrameRate = 0.0;
        format.GetDoubleValue(Tag::AV_PLAYER_VIDEO_FRAME_RATE, videoFrameRate);
        MEDIA_LOG_I("Video Avg Frame Rate: %{public}f fps", videoFrameRate);
    }
    std::string msg = "lagEvent=Demuxer ReadSample";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessAudioDecoderInitLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessAudioDecoderInitLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessAudioDecoderInitLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=AudioDecoder Init";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessAudioDecoderInitFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessAudioDecoderInitFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessAudioDecoderInitFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "freezeEvent=AudioDecoder Init";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessAudioCodecStartLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessAudioCodecStartLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessAudioCodecStartLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=AudioCodec Start";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessAudioCodecStartFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessAudioCodecStartFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessAudioCodecStartFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "freezeEvent=AudioCodec Start";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessVideoDecoderInitLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessVideoDecoderInitLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessVideoDecoderInitLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=VideoDecoder Init";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessVideoDecoderInitFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessVideoDecoderInitFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessVideoDecoderInitFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "freezeEvent=VideoDecoder Init";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessMediaCodecStartLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessMediaCodecStartLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessMediaCodecStartLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=MediaCodec Start";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessMediaCodecStartFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessMediaCodecStartFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessMediaCodecStartFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "freezeEvent=MediaCodec Start";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessAudioRenderLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessAudioRenderLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    const Format& format = AnyCast<Format>(event.param);
    AudioRenderInfo audioInfo;
    format.GetLongValue(Tag::AV_PLAYER_AUDIORENDER_WARNING, audioInfo.timeout);
    format.GetIntValue(Tag::AV_PLAYER_SAMPLE_RATE, audioInfo.sampleRate);
    format.GetIntValue(Tag::AV_PLAYER_AUDIO_CHANNEL_COUNT, audioInfo.channelCount);
    std::string msg = "lagEvent=AudioRender";
    MEDIA_LOG_W("AudioRenderInfo event reported, lagDuration=" PUBLIC_LOG_D64
            ", Sample Rate = " PUBLIC_LOG_D32,
            ", Audio Channel Count =" PUBLIC_LOG_D32,
            ", msg=" PUBLIC_LOG_S,
            audioInfo.timeout, audioInfo.sampleRate, audioInfo.channelCount, msg.c_str());
    agent->ReportAudioRenderEvent(audioInfo, msg);
}

void DfxAgent::ProcessAudioRenderFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessAudioRenderFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessAudioRenderFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "freezeEvent=AudioRender Freeze";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessVideoOutputRateEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    double rate = AnyCast<double>(event.param);
    std::string msg = "RateEvent=Video Output Rate";
    agent->ReportVideoRateEvent(rate, msg);
}

void DfxAgent::ProcessVideoRenderRateEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    double rate = AnyCast<double>(event.param);
    std::string msg = "RateEvent=Video Render Rate";
    agent->ReportVideoRateEvent(rate, msg);
}

void DfxAgent::ProcessVideoRenderLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessVideoRenderLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessVideoRenderLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=Video RenderOutputBuffer";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessSeekLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessSeekLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessSeekLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=seek";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessSeekFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessSeekrFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessSeekrFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "freezeEvent=Seek Freeze";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessSetDataSourceLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessSetDataSourceLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessSetDataSourceLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=SetDataSource";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessInnerAPILagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessInnerAPILagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);

    std::string eventMsg;
    int64_t lagDuration = 0;

    try {
        eventMsg = AnyCast<std::string>(event.param);
        auto pos = eventMsg.find(" took ");
        if (pos != std::string::npos) {
            auto start = pos + offset;
            auto end = eventMsg.find(" ms");
            if (end != std::string::npos && end > start) {
                std::string durationStr = eventMsg.substr(start, end - start);
                lagDuration = std::stoll(durationStr);
            }
        }
    } catch (const std::exception &e) {
        MEDIA_LOG_E("Failed to parse event.param: %s", e.what());
        return;
    }

    MEDIA_LOG_I("ProcessInnerAPILagEvent, " PUBLIC_LOG_S, eventMsg.c_str());
    
    agent->ReportLagEvent(lagDuration, eventMsg);
}

void DfxAgent::ProcessParamSettingsLagEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessParamSettingsLagEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t lagDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessParamSettingsLagEvent lagDuration = " PUBLIC_LOG_D32, lagDuration);
    std::string msg = "lagEvent=ParamSettings";
    agent->ReportLagEvent(lagDuration, msg);
}

void DfxAgent::ProcessParamSettingsFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessParamSettingsFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeDuration = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessParamSettingsFreezeEvent  freezeDuration = " PUBLIC_LOG_D32, freezeDuration);
    std::string msg = "freezeEvent=ParamSettings Freeze";
    agent->ReportFreezeEvent(freezeDuration, msg);
}

void DfxAgent::ProcessSourcePluginEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessSourcePluginEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    const Format& format = AnyCast<Format>(event.param);
    SourceDfxInfo sourcePluginInfo;
    format.GetLongValue(Tag::AV_PLAYER_DOWNLOAD_BITRATE, sourcePluginInfo.downloadBitRate);
    format.GetLongValue(Tag::AV_PLAYER_READ_BITRATE, sourcePluginInfo.readBitRate);
    format.GetLongValue(Tag::AV_PLAYER_BUFFER_SIZE, sourcePluginInfo.bufferSize);
    MEDIA_LOG_W("sourcePluginInfo event reported, downloadBitRate=" PUBLIC_LOG_D64
            ", readBitRate = " PUBLIC_LOG_D64
            ", bufferSize =" PUBLIC_LOG_D64,
            sourcePluginInfo.downloadBitRate, sourcePluginInfo.readBitRate, sourcePluginInfo.bufferSize);
    std::string msg = "msgEvent=Source Plugin Info";
    agent->ReportSourcePluginEvent(sourcePluginInfo, msg);
}

void DfxAgent::ProcessSourcePluginFreezeEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessSourcePluginFreezeEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    int64_t freezeTimes = AnyCast<int64_t>(event.param);
    MEDIA_LOG_I("ProcessSourcePluginFreezeEvent  freezeTimes = " PUBLIC_LOG_D64, freezeTimes);
}

void DfxAgent::ProcessDemuxerDtsEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessDemuxerDtsEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    std::string DtsEvent = AnyCast<std::string>(event.param);
    MEDIA_LOG_I("ProcessDemuxerDtsEvent, " PUBLIC_LOG_S, DtsEvent.c_str());
}

void DfxAgent::ProcessPtsEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    MEDIA_LOG_I("ProcessPtsEvent in");
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    std::string PtsEvent = AnyCast<std::string>(event.param);
    MEDIA_LOG_I("ProcessPtsEvent, " PUBLIC_LOG_S, PtsEvent.c_str());
}

void DfxAgent::UpdateDfxInfo(const DfxEvent &event)
{
    auto data = AnyCast<MainPerfData>(event.param);
    perfDataMap_.insert_or_assign(event.callerName, data);
    FALSE_RETURN_NOLOG(needPrintPerfLog_);
    MEDIA_LOG_W("%{public}s", GetPerfStr(true).c_str());
}

std::string DfxAgent::GetPerfStr(const bool needWaitAllData)
{
    bool isAllDataReady = true;
    std::string waitFor = "not all ready, wait for";
    std::string perfStr = needPrintPerfLog_ ? "AfterLag\n" : "Lag\n";
    for (auto it = PERF_ITEM_NECESSITY.begin(); it != PERF_ITEM_NECESSITY.end(); ++it) {
        auto dataMapIt = perfDataMap_.find(it->first);
        if (dataMapIt != perfDataMap_.end()) {
            perfStr += "[" + it->first + " speed] max " + std::to_string(dataMapIt->second.max) + " min " +
                std::to_string(dataMapIt->second.min) + " avg " + std::to_string(dataMapIt->second.avg) + "\n";
        } else if (!it->second) {
            perfStr += "not enough data, but " + it->first + " is not bottleneck\n";
        } else {
            waitFor += " " + it->first;
            isAllDataReady = false;
        }
    }
    if (isAllDataReady) {
        perfDataMap_.clear();
    }
    needPrintPerfLog_ = !isAllDataReady;
    return (!isAllDataReady && needWaitAllData) ? waitFor : perfStr;
}
}  // namespace Media
}  // namespace OHOS