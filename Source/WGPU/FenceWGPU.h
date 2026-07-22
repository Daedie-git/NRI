// © 2026 NVIDIA Corporation

#pragma once

namespace nri {

struct FenceSubmissionWGPU {
    uint64_t value = 0;
#if defined(__EMSCRIPTEN__)
    WGPUFuture future = WGPU_FUTURE_INIT;
#else
    WGPUSubmissionIndex index = 0;
#endif
};

struct FenceWGPU final : public DebugNameBase {
    inline DeviceWGPU& GetDevice() const {
        return m_Device;
    }

    inline FenceWGPU(DeviceWGPU& device)
        : m_Submissions(device.GetStdAllocator())
        , m_Device(device) {
    }

#if defined(__EMSCRIPTEN__)
    void Signal(uint64_t value);
#else
    void Signal(uint64_t value, WGPUSubmissionIndex submissionIndex);
#endif
    Result Create(uint64_t initialValue);
    bool IsSatisfiedBySubmissionOrder(uint64_t value);

    // NRI

    void Wait(uint64_t value);
    uint64_t GetValue();

private:
    uint64_t UpdateCompletedValue();

private:
#if defined(__EMSCRIPTEN__)
    Lock m_Lock;
#else
    std::mutex m_Mutex;
    std::condition_variable m_ConditionVariable;
#endif
    Vector<FenceSubmissionWGPU> m_Submissions;
    DeviceWGPU& m_Device;
    uint64_t m_SubmittedValue = 0;
    uint64_t m_CompletedValue = 0;
    bool m_IsSwapChainSemaphore = false;
};

} // namespace nri
