#include "nanostack/ops.hpp"

namespace nanostack {
    double  sum_buffer(std::span <const float> data){
        double total = 0.0;
        for (float val : data) {
            total += static_cast<double>(val); 
        }
        return total;
    }
}