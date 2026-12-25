#pragma once

#include <torch/torch.h>

#include <opencv2/core.hpp>

namespace doomrl {
    torch::Tensor toTensor(const cv::Mat& observation);
}  // namespace doomrl
