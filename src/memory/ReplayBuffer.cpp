#include "memory/ReplayBuffer.hpp"

#include <algorithm>

namespace doomrl {
    ReplayBuffer::ReplayBuffer(int64_t capacity, int channels, int obsSize)
        : capacity{capacity},
          observations{torch::zeros({capacity, channels, obsSize, obsSize}, torch::kUInt8)},
          actions{torch::zeros({capacity}, torch::kInt64)},
          rewards{torch::zeros({capacity}, torch::kFloat32)},
          nextObservations{torch::zeros({capacity, channels, obsSize, obsSize}, torch::kUInt8)},
          dones{torch::zeros({capacity}, torch::kFloat32)} {
    }

    void ReplayBuffer::add(const torch::Tensor& observation, int action, float reward,
                           const torch::Tensor& nextObservation, bool done) {
        observations[position].copy_(observation);
        actions[position] = action;
        rewards[position] = reward;
        nextObservations[position].copy_(nextObservation);
        dones[position] = done ? 1.0f : 0.0f;

        position = (position + 1) % capacity;
        count = std::min(count + 1, capacity);
    }

    Batch ReplayBuffer::sample(int64_t batchSize, torch::Device device) const {
        const torch::Tensor indices = torch::randint(count, {batchSize}, torch::kInt64);
        return Batch{
            observations.index_select(0, indices).to(device),
            actions.index_select(0, indices).to(device),
            rewards.index_select(0, indices).to(device),
            nextObservations.index_select(0, indices).to(device),
            dones.index_select(0, indices).to(device),
        };
    }

    int64_t ReplayBuffer::size() const {
        return count;
    }
}  // namespace doomrl
