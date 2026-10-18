// © 2026 NVIDIA Corporation

#pragma once

namespace nri {

struct BufferWGPU final : public DebugNameBase {
    inline operator WGPUBuffer() const {
        return m_Buffer;
    }

    inline DeviceWGPU& GetDevice() const {
        return m_Device;
    }

    inline const BufferDesc& GetDesc() const {
        return m_Desc;
    }

    inline uint64_t GetSize() const {
        return m_Desc.size;
    }

    inline bool IsHostReadback() const {
        return m_MemoryLocation == MemoryLocation::HOST_READBACK;
    }

    inline BufferWGPU(DeviceWGPU& device)
        : m_CpuMemory(device.GetStdAllocator())
        , m_Device(device) {
    }

    ~BufferWGPU();

    Result Create(const BufferDesc& bufferDesc);
    Result Create(const BufferDesc& bufferDesc, MemoryLocation memoryLocation);
    Result SetHostVisible(MemoryLocation memoryLocation);
    void FlushHostWrites(uint64_t offset, uint64_t size); // queues the CPU copy of an upload buffer range before GPU reads

    // DebugNameBase

    inline void SetDebugName(const char* name) NRI_DEBUG_NAME_OVERRIDE {
        MaybeUnused(name);
    }

    // NRI

    void Unmap();
    void* Map(uint64_t offset, uint64_t size);

private:
    Result CreateNativeBuffer();

private:
    Vector<uint8_t> m_CpuMemory;
    BufferDesc m_Desc = {};
    DeviceWGPU& m_Device;
    WGPUBuffer m_Buffer = nullptr;
    const void* m_MappedReadback = nullptr;
#if defined(__EMSCRIPTEN__)
    // The browser cannot block a frame on a map. The first Map starts it and reports not-ready (nullptr);
    // a later call after the event loop delivered the callback returns the range.
    struct PendingMap;
    PendingMap* m_PendingMap = nullptr;
#endif
    uint64_t m_MapOffset = 0;
    uint64_t m_MapSize = 0;
    MemoryLocation m_MemoryLocation = MemoryLocation::DEVICE;
};

} // namespace nri
