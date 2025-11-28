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
    constexpr int64_t NS_PER_MS = 1000000; // ms change to ns
    constexpr int64_t TIME_S1_NS = 2 * NS_PER_MS; // 2ms
    constexpr int64_t TIME_S2_NS = 10 * NS_PER_MS; // 10ms
    constexpr int64_t TIME_S3_NS = 3 * NS_PER_MS; // 3ms
    ConcurrentUidSet g_appUidSet{};
    const std::string SOURCE = "SRC";
    const std::string DEMUXER = "DEMUX";
    const std::string VIDEO_SINK = "VSINK";
    const std::string AUDIO_SINK = "ASINK";
    const std::string VIDEO_RENDERER = "VRNDR";

    struct StallingTimestamps {
        int64_t timeDemuxerStart = 0;
        int64_t timeDecoderStart = 0;
        int64_t timeAVSyncStart = 0;
        int64_t timeRenderStart = 0;
        int64_t timeCurFrameRender = 0;
        int64_t timePreFrameRender = 0;
        int64_t timeFrameInterval = 0;
    };
}

const std::map<DfxEventType, DfxEventHandleFunc> DfxAgent::DFX_EVENT_HANDLERS_ = {
    { DfxEventType::DFX_INFO_PLAYER_VIDEO_LAG, DfxAgent::ProcessVideoLagEvent },
    { DfxEventType::DFX_INFO_PLAYER_AUDIO_LAG, DfxAgent::ProcessAudioLagEvent },
    { DfxEventType::DFX_INFO_PLAYER_STREAM_LAG, DfxAgent::ProcessStreamLagEvent },
    { DfxEventType::DFX_INFO_PLAYER_EOS_SEEK, DfxAgent::ProcessEosSeekEvent },
    { DfxEventType::DFX_INFO_PERF_REPORT, DfxAgent::ProcessPerfInfoEvent },
    { DfxEventType::DFX_EVENT_STALLING, DfxAgent::ProcessMetricsEvent },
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

void DfxAgent::ReportEosSeek0Event(int32_t appUid)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    dfxTask_->SubmitJobOnce([appUid, appName = appName_] {
        FALSE_RETURN(g_appUidSet.IsAppFirstEvent(appUid));
        HiSysEventWrite(OHOS::HiviewDFX::HiSysEvent::Domain::MULTI_MEDIA,
            "EOS_SEEK_0",
            OHOS::HiviewDFX::HiSysEvent::EventType::STATISTIC,
            "APP_NAME", appName,
            "APP_UID", appUid);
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
    });
}

void DfxAgent::SetMetricsCallback(DfxEventHandleFunc cb)
{
    FALSE_RETURN(dfxTask_ != nullptr);
    std::weak_ptr<DfxAgent> agent = shared_from_this();
    dfxTask_->SubmitJobOnce([agent, cb] {
        auto ptr = agent.lock();
        FALSE_RETURN_MSG(ptr != nullptr, "DfxAgent is released");
        ptr->metricsCallback_ = cb;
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

void DfxAgent::ProcessMetricsEvent(std::weak_ptr<DfxAgent> ptr, const DfxEvent &event)
{
    auto agent = ptr.lock();
    FALSE_RETURN(agent != nullptr);
    agent->ReportMetricsEvent(event);
}

void DfxAgent::UpdateDfxInfo(const DfxEvent &event)
{
    auto data = AnyCast<MainPerfData>(event.param);
    perfDataMap_.insert_or_assign(event.callerName, data);
    FALSE_RETURN_NOLOG(needPrintPerfLog_);
    MEDIA_LOG_D("%{public}s", GetPerfStr(true).c_str());
}

static bool FindTimeStampByStage(const std::vector<int64_t> &timeStampList, int64_t stage, int64_t &time)
{
    bool found = false;
    auto it = std::find(timeStampList.begin(), timeStampList.end(), stage);
    if (it != timeStampList.end()) {
        size_t stageIndex = std::distance(timeStampList.begin(), it);
        if (stageIndex + 1 < timeStampList.size()) {
            time = timeStampList[stageIndex + 1];
            found = true;
        }
    }
    MEDIA_LOG_D("FindTimeStampByStage stage:" PUBLIC_LOG_D64 "timestamp: %{public}" PRId64 "found: %{public}d", stage,
        time, found);
    return found;
}

static bool ExtractStallingTimestamps(const std::vector<int64_t>& timeStampList, StallingTimestamps& ts)
{
    int64_t demuxerStartStage = static_cast<int64_t>(StallingStage::DEMUXER_START);
    int64_t decoderStartStage = static_cast<int64_t>(StallingStage::DECODER_START);
    int64_t avSyncStartStage = static_cast<int64_t>(StallingStage::AVSYNC_START);
    int64_t renderStartStage = static_cast<int64_t>(StallingStage::RENDERER_START);
    int64_t renderCurFrameStage = static_cast<int64_t>(StallingStage::RENDERER_PTS);
    int64_t customPreFrameStage = static_cast<int64_t>(StallingStage::CUSTOM_PRE_FRAME);
    int64_t customFrameInterval = static_cast<int64_t>(StallingStage::CUSTOM_FRAME_INTERVAL);

    FindTimeStampByStage(timeStampList, demuxerStartStage, ts.timeDemuxerStart);
    FindTimeStampByStage(timeStampList, decoderStartStage, ts.timeDecoderStart);
    FindTimeStampByStage(timeStampList, avSyncStartStage, ts.timeAVSyncStart);
    FindTimeStampByStage(timeStampList, renderStartStage, ts.timeRenderStart);
    FindTimeStampByStage(timeStampList, renderCurFrameStage, ts.timeCurFrameRender);
    FindTimeStampByStage(timeStampList, customPreFrameStage, ts.timePreFrameRender);
    FindTimeStampByStage(timeStampList, customFrameInterval, ts.timeFrameInterval);
    return true;
    // bool ret = FindTimeStampByStage(timeStampList, demuxerStartStage, ts.timeDemuxerStart) &&
    //     FindTimeStampByStage(timeStampList, decoderStartStage, ts.timeDecoderStart) &&
    //     FindTimeStampByStage(timeStampList, avSyncStartStage, ts.timeAVSyncStart) &&
    //     FindTimeStampByStage(timeStampList, renderStartStage, ts.timeRenderStart) &&
    //     FindTimeStampByStage(timeStampList, renderCurFrameStage, ts.timeCurFrameRender) &&
    //     FindTimeStampByStage(timeStampList, customPreFrameStage, ts.timePreFrameRender) &&
    //     FindTimeStampByStage(timeStampList, customFrameInterval, ts.timeFrameInterval);
    // return ret;
}

void DfxAgent::ReportMetricsEvent(const DfxEvent &event)
{
    auto timeStampList = AnyCast<std::vector<int64_t>>(event.param);
    StallingTimestamps ts;
    if (!ExtractStallingTimestamps(timeStampList, ts)) {
        // return;
    }
    auto texpNs = ts.timePreFrameRender + ts.timeFrameInterval;
    if (ts.timeDemuxerStart > (texpNs - TIME_S1_NS - TIME_S2_NS - TIME_S3_NS)) {
        MEDIA_LOG_I("PLAYER_LAG stalling lag at loader stage.");
    }
    if (ts.timeDemuxerStart < (texpNs - TIME_S1_NS - TIME_S2_NS - TIME_S3_NS)) {
        MEDIA_LOG_I("PLAYER_LAG stalling lag at demuxer stage.");
    }
    if (ts.timeDecoderStart < (texpNs - TIME_S2_NS - TIME_S3_NS)) {
        MEDIA_LOG_I("PLAYER_LAG stalling lag at decoder stage.");
    }
    if (ts.timeAVSyncStart < (texpNs - TIME_S3_NS)) {
        MEDIA_LOG_I("PLAYER_LAG stalling lag at AVSync stage.");
    }

    int64_t delayTimeNs = 0;
    int32_t playWaterLine = 10 * NS_PER_MS; // 10ms
    if (ts.timeCurFrameRender > (texpNs + playWaterLine)) {
        delayTimeNs = ts.timeCurFrameRender - (texpNs + playWaterLine);
        totalStallingDuration_ += delayTimeNs;
        totalStallingTimes_++;
    }

    // if (delayTimeNs >= 0) {
        auto info = AVMetricsEvent{
            .timeStamp = ts.timeRenderStart,
            .playbackPosition = ts.timeCurFrameRender,
            .details = {
                {std::to_string(static_cast<int32_t>(OHOS::Media::MediaType::MEDIA_TYPE_VID)), delayTimeNs}
            },
        };

        DfxEvent eventCopy;
        eventCopy.param = info;
        metricsCallback_(shared_from_this(), eventCopy);
    // }
}

void DfxAgent::GetTotalStallingDuration(int64_t* duration)
{
    *duration = totalStallingDuration_;
    totalStallingDuration_ = 0;
}

void DfxAgent::GetTotalStallingTimes(int64_t* times)
{
    *times = totalStallingTimes_;
    totalStallingTimes_ = 0;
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