#pragma once

#include <torch/torch.h>

namespace doomrl {
    class DeepQNetworkImpl : public torch::nn::Module {
    private:
        torch::nn::Conv2d conv1{nullptr};
        torch::nn::Conv2d conv2{nullptr};
        torch::nn::Conv2d conv3{nullptr};
        torch::nn::Linear fc1{nullptr};
        torch::nn::Linear fc2{nullptr};

    public:
        DeepQNetworkImpl(int channels, int obsSize, int numActions);

        torch::Tensor forward(torch::Tensor x);
    };

    TORCH_MODULE(DeepQNetwork);
}  // namespace doomrl
