#include "hyperloglog/hyperloglog.h"

#include <algorithm>
#include <cmath>

namespace hyperloglog
{

  template <typename KeyType>
  HyperLogLog<KeyType>::HyperLogLog(std::int16_t n_bits)
      : b_(n_bits < 0 ? 0 : n_bits),
        m_(n_bits < 0 ? 0 : (1ULL << n_bits)),
        cardinality_(0),
        regs_(m_, 0) {}

  template <typename KeyType>
  auto HyperLogLog<KeyType>::ComputeBinary(const std::size_t &hash) const -> std::bitset<BITSET_CAPACITY>
  {
    return std::bitset<BITSET_CAPACITY>(hash);
  }

  template <typename KeyType>
  auto HyperLogLog<KeyType>::PositionOfLeftmostOne(const std::bitset<BITSET_CAPACITY> &bset) const -> std::uint64_t
  {
    for (int i = b_; i < BITSET_CAPACITY; i++)
    {
      if (bset[BITSET_CAPACITY - 1 - i])
      {
        return static_cast<std::uint64_t>(i - b_ + 1);
      }
    }
    return static_cast<std::uint64_t>(BITSET_CAPACITY - b_ + 1);
  }

  template <typename KeyType>
  auto HyperLogLog<KeyType>::AddElem(KeyType val) -> void
  {
    if (m_ == 0)
    {
      return;
    }

    const auto bset = ComputeBinary(CalculateHash(val));
    std::size_t ind = 0;
    for (int i = 0; i < b_; i++)
    {
      ind = (ind << 1U) | static_cast<std::size_t>(bset[BITSET_CAPACITY - 1 - i]);
    }
    const auto p = static_cast<std::uint8_t>(PositionOfLeftmostOne(bset));

    std::lock_guard<std::mutex> lock(mutex_stripes_[ind % STRIPE_MUTEX_QUANTITY]);
    regs_[ind] = std::max(regs_[ind], p);
  }

  template <typename KeyType>
  auto HyperLogLog<KeyType>::ComputeCardinality() -> void
  {
    if (m_ == 0)
    {
      cardinality_ = 0;
      return;
    }

    double sum = 0;
    for (std::size_t i = 0; i < regs_.size(); ++i)
    {
      std::lock_guard<std::mutex> lock(mutex_stripes_[i % STRIPE_MUTEX_QUANTITY]);
      const std::uint8_t r = regs_[i];
      sum += std::pow(2.0, -static_cast<double>(r));
    }
    const double m = static_cast<double>(m_);
    cardinality_ = static_cast<std::size_t>(std::floor(CONSTANT * m * m / sum));
  }

  template class HyperLogLog<std::int64_t>;
  template class HyperLogLog<std::string>;

} // namespace hyperloglog
