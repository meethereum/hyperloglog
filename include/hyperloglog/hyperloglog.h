#pragma once

#include <array>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <vector>

/** @brief Capacity of the hash bit stream. */
static constexpr int BITSET_CAPACITY = 64;

static constexpr int STRIPE_MUTEX_QUANTITY = 64;

namespace hyperloglog
{

  template <typename KeyType>
  class HyperLogLog
  {
    static constexpr double CONSTANT = 0.79402;
    int b_;
    std::size_t m_;
    std::size_t cardinality_;
    std::vector<std::uint8_t> regs_;
    std::array<std::mutex, STRIPE_MUTEX_QUANTITY> mutex_stripes_;

  public:
    HyperLogLog() = delete;
    explicit HyperLogLog(std::int16_t n_bits);

    auto GetCardinality() const -> std::size_t { return cardinality_; }
    auto AddElem(KeyType val) -> void;
    auto ComputeCardinality() -> void;

  private:
    inline auto CalculateHash(KeyType val) -> std::size_t { return std::hash<KeyType>{}(val); }

    auto ComputeBinary(const std::size_t &hash) const -> std::bitset<BITSET_CAPACITY>;
    auto PositionOfLeftmostOne(const std::bitset<BITSET_CAPACITY> &bset) const -> std::uint64_t;
  };

} // namespace hyperloglog
