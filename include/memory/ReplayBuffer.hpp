#pragma once

#include <torch/torch.h>

#include <cstdint>

namespace doomrl {
    struct Batch {
        torch::Tensor observations;
        torch::Tensor actions;
        torch::Tensor rewards;
        torch::Tensor nextObservations;
        torch::Tensor dones;
    };

    class ReplayBuffer {
    private:
        int64_t capacity;
        int64_t position = 0;
        int64_t count = 0;
        torch::Tensor observations;
        torch::Tensor actions;
        torch::Tensor rewards;
        torch::Tensor nextObservations;
        torch::Tensor dones;

    public:
        ReplayBuffer(int64_t capacity, int channels, int obsSize);

        void add(const torch::Tensor& observation, int action, float reward,
                 const torch::Tensor& nextObservation, bool done);

        Batch sample(int64_t batchSize, torch::Device device) const;

        int64_t size() const;
    };
}  // namespace doomrl
