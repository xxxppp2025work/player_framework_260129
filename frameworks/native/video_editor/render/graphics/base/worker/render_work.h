/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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
#ifndef OH_VEF_RENDER_THREAD_H
#define OH_VEF_RENDER_THREAD_H

#include "render/graphics/base/queue/RenderFifoQueue.h"
#include "render/graphics/base/task/render_task_interface.h"
#include "render/graphics/base/worker/render_work_interface.h"
#include <thread>

#define RENDER_QUEUE_SIZE 4
#define COMMON_TASK_TAG 0
#define PREVIEW_TASK_TAG 1
#define EXPORT_TASK_TAG 2
#define SLEEP_TIMEOUT 1000

namespace OHOS {
namespace Media {
template <typename QUEUE = RenderFifoQueue<RenderTaskPtr<void>>>
class RenderThread : public RenderWorkItf<typename QUEUE::DataType> {
public:
    typedef typename QUEUE::DataType LocalTaskType;
    static_assert(std::is_base_of<RenderQueueItf<LocalTaskType>, QUEUE>::value,
        "QUEUE should be derived from RenderQueueItf");

    explicit RenderThread(
        size_t, std::function<void()> idleTsk = []() {});
    virtual ~RenderThread();
    virtual void AddTask(
        const LocalTaskType&, bool overwrite = false, std::function<void()> callback = []() {}) override;
    virtual void Start() override;
    virtual void Stop() override;
    virtual void ClearTaskQueue();

protected:
    virtual void Run() override;

    QUEUE* m_localMsgQueue = nullptr;
    volatile bool m_isWorking = false;
    volatile bool m_isStopped = true;

    std::mutex cvMutex;
    std::condition_variable cvFull;
    std::condition_variable cvEmpty;
    std::function<void()> idleTask;

    std::thread* t{ nullptr };
    size_t qSize;
};

template <typename QUEUE>
RenderThread<QUEUE>::RenderThread(size_t queueSize, std::function<void()> idleTask)
    : idleTask(idleTask), qSize(queueSize)
{
    m_localMsgQueue = new (std::nothrow) QUEUE();
}

template <typename QUEUE> RenderThread<QUEUE>::~RenderThread()
{
    Stop();
    t->join();
    delete t;
    delete m_localMsgQueue;
}

template <typename QUEUE>
void RenderThread<QUEUE>::AddTask(const LocalTaskType& task, bool overwrite, std::function<void()> callback)
{
    std::unique_lock<std::mutex> lk(cvMutex);
    cvFull.wait(lk, [this, &task]() {
        return (GetTag(task) == PREVIEW_TASK_TAG) || (m_localMsgQueue->GetSize() < this->qSize) || (!m_isWorking);
    });
    if (m_isWorking) {
        if (overwrite) {
            LocalTaskType t = m_localMsgQueue->Find(task);
            if (t != nullptr) {
                SetFunc(t, callback);
                SetTag(t, COMMON_TASK_TAG);
            }
        }
        m_localMsgQueue->Push(task);
        lk.unlock();
        cvEmpty.notify_one();
    }
}

template <typename QUEUE> void RenderThread<QUEUE>::Start()
{
    if (m_isStopped) {
        {
            std::unique_lock<std::mutex> lk(cvMutex);
            m_isWorking = true;
        }
        t = new (std::nothrow) std::thread([this]() {
            this->m_isStopped = false;
            this->Run();
            this->m_isStopped = true;
        });
        while (m_isStopped) {
            std::this_thread::sleep_for(std::chrono::microseconds(SLEEP_TIMEOUT));
        }
    }
}

template <typename QUEUE> void RenderThread<QUEUE>::Stop()
{
    {
        std::unique_lock<std::mutex> lk(cvMutex);
        m_isWorking = false;
    }
    cvEmpty.notify_all();
    while (!m_isStopped) {
        std::this_thread::sleep_for(std::chrono::microseconds(SLEEP_TIMEOUT));
    }
}

template <typename QUEUE> void RenderThread<QUEUE>::ClearTaskQueue()
{
    std::unique_lock<std::mutex> lk(cvMutex);
    m_localMsgQueue->RemoveAll();
}

template <typename QUEUE> void RenderThread<QUEUE>::Run()
{
    while (m_isWorking) {
        std::unique_lock<std::mutex> lk(cvMutex);
        bool cvRet = cvEmpty.wait_for(lk, std::chrono::milliseconds(2500),
            [this]() { return (m_localMsgQueue->GetSize() > 0) || (!m_isWorking); });
        if (cvRet) {
            LocalTaskType task;
            bool ret = m_localMsgQueue->Pop(task);
            lk.unlock();
            cvFull.notify_one();
            if (ret) {
                task->Run();
            }
        } else {
            lk.unlock();
            idleTask();
        }
    }
};
}
}

#endif