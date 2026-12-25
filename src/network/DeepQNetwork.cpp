#include "network/DeepQNetwork.hpp"

namespace {
    int convOutput(int size, int kernel, int stride) {
        return (size - kernel) / stride + 1;
    }
}  // namespace

namespace doomrl {
    DeepQNetworkImpl::DeepQNetworkImpl(int channels, int obsSize, int numActions) {
        conv1 = register_module(
            "conv1", torch::nn::Conv2d(torch::nn::Conv2dOptions(channels, 32, 8).stride(4)));
        conv2 = register_module("conv2",
                                torch::nn::Conv2d(torch::nn::Conv2dOptions(32, 64, 4).stride(2)));
        conv3 = register_module("conv3",
                                torch::nn::Conv2d(torch::nn::Conv2dOptions(64, 64, 3).stride(1)));

        const int size = convOutput(convOutput(convOutput(obsSize, 8, 4), 4, 2), 3, 1);
        fc1 = register_module("fc1", torch::nn::Linear(64 * size * size, 512));
        fc2 = register_module("fc2", torch::nn::Linear(512, numActions));
    }

    torch::Tensor DeepQNetworkImpl::forward(torch::Tensor x) {
        x = x.to(torch::kFloat32).div(255.0);
        x = torch::relu(conv1(x));
        x = torch::relu(conv2(x));
        x = torch::relu(conv3(x));
        x = x.flatten(1);
        x = torch::relu(fc1(x));
        return fc2(x);
    }
}  // namespace doomrl
