#include "network/Convert.hpp"

namespace doomrl {
    torch::Tensor toTensor(const cv::Mat& observation) {
        const cv::Mat continuous = observation.isContinuous() ? observation : observation.clone();
        return torch::from_blob(continuous.data,
                                {continuous.rows, continuous.cols, continuous.channels()},
                                torch::kUInt8)
            .permute({2, 0, 1})
            .clone(torch::MemoryFormat::Contiguous);
    }
}  // namespace doomrl
