#pragma once

#include <cstdint>
#include <string>

namespace nanostack {

enum class DeviceType : uint8_t {
    CPU,
    CUDA,
    Meta,
};

struct Device {
    DeviceType type = DeviceType::CPU;
    int8_t index = 0;

    bool operator==(const Device&) const = default;

    static constexpr Device cpu() noexcept { return {DeviceType::CPU, 0}; }
    static constexpr Device cuda(int8_t idx = 0) noexcept { return {DeviceType::CUDA, idx}; }
    static constexpr Device meta() noexcept { return {DeviceType::Meta, 0}; }

    std::string str() const {
        switch (type) {
            case DeviceType::CPU:  return "cpu";
            case DeviceType::CUDA: return "cuda:" + std::to_string(index);
            case DeviceType::Meta: return "meta";
        }
        return "unknown";
    }
};

}  // namespace nanostack
