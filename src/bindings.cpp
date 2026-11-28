#include <nanobind/nanobind.h>
#include <nanobind/ndarray.h>
#include <span>

#include "nanostack/ops.hpp"

namespace nb = nanobind;

NB_MODULE(_nanostack_ext, m) {
    m.doc() = "C++ extension module for nanostack";

    m.def(
        "sum_buffer",
        [](nb::ndarray<const float, nb::c_contig, nb::device::cpu> arr) {
            std::span<const float> view(arr.data(), arr.size());
            return nanostack::sum_buffer(view);
        },
        nb::arg("data").noconvert(),
        "Sum all elements of a contiguous float32 CPU buffer.");
}
