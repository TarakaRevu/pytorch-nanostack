#pragma once

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string_view>

namespace nanostack {

enum class DType : uint8_t {
    Float32,
    Float16,
    BFloat16,
    Int8,
    Int4,
    Bool,
    Int64,
};

constexpr size_t dtype_bits(DType dt) {
    switch (dt) {
        case DType::Int4:     return 4;
        case DType::Int8:
        case DType::Bool:     return 8;
        case DType::Float16:
        case DType::BFloat16: return 16;
        case DType::Float32:  return 32;
        case DType::Int64:    return 64;
    }
    throw std::invalid_argument("Unknown DType");
}

constexpr size_t dtype_nbytes(DType dt, size_t numel) {
    return (dtype_bits(dt) * numel + 7) / 8;
}

constexpr std::string_view dtype_name(DType dt) noexcept {
    switch (dt) {
        case DType::Float32:  return "float32";
        case DType::Float16:  return "float16";
        case DType::BFloat16: return "bfloat16";
        case DType::Int8:     return "int8";
        case DType::Int4:     return "int4";
        case DType::Bool:     return "bool";
        case DType::Int64:    return "int64";
    }
    return "unknown";
}

// Compile-time mapping from C++ scalar types to DType
template <typename T>
struct CppTypeToDType;

template <> struct CppTypeToDType<float>   { static constexpr DType value = DType::Float32; };
template <> struct CppTypeToDType<int8_t>  { static constexpr DType value = DType::Int8; };
template <> struct CppTypeToDType<bool>    { static constexpr DType value = DType::Bool; };
template <> struct CppTypeToDType<int64_t> { static constexpr DType value = DType::Int64; };

template <typename T>
inline constexpr DType cpp_type_to_dtype_v = CppTypeToDType<T>::value;

}  // namespace nanostack
