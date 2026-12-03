#pragma once
#include <array>
#include <atomic>

namespace soundemote::flower_child
{
// Product-local SPSC display channel. Audio never waits or overwrites a frame
// being read. Full means drop this display frame, never an audio sample.
class ScopeFrames
{
  public:
    using Frame = std::array<float, 128>;
    bool push(const Frame &frame)
    {
        const auto write = writeIndex.load(std::memory_order_relaxed),
                   next = (write + 1) % capacity;
        if (next == readIndex.load(std::memory_order_acquire))
            return false;
        frames[write] = frame;
        writeIndex.store(next, std::memory_order_release);
        return true;
    }
    bool pop(Frame &frame)
    {
        const auto read = readIndex.load(std::memory_order_relaxed);
        if (read == writeIndex.load(std::memory_order_acquire))
            return false;
        frame = frames[read];
        readIndex.store((read + 1) % capacity, std::memory_order_release);
        return true;
    }

  private:
    static constexpr unsigned capacity = 8;
    static_assert(std::atomic<unsigned>::is_always_lock_free);
    std::array<Frame, capacity> frames{};
    std::atomic<unsigned> readIndex{0}, writeIndex{0};
};
} // namespace soundemote::flower_child
