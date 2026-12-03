#pragma once

#include <bitset>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

static constexpr int DENSE_BUCKET_SIZE = 4;
static constexpr int OVERFLOW_BUCKET_SIZE = 3;
static constexpr int TOTAL_BUCKET_SIZE = DENSE_BUCKET_SIZE + OVERFLOW_BUCKET_SIZE;

namespace hyperloglog {

template <typename KeyType>
class HyperLogLogPresto {
  static constexpr double CONSTANT = 0.79402;

 public:
  HyperLogLogPresto() = delete;
  explicit HyperLogLogPresto(std::int16_t n_leading_bits);

  auto GetDenseBucket() const -> std::vector<std::bitset<DENSE_BUCKET_SIZE>> { return dense_bucket_; }
  auto GetOverflowBucketofIndex(std::uint16_t idx) -> std::bitset<OVERFLOW_BUCKET_SIZE> { return overflow_bucket_[idx]; }
  auto GetCardinality() const -> std::uint64_t { return cardinality_; }

  auto AddElem(KeyType val) -> void;
  auto ComputeCardinality() -> void;

 private:
  inline auto CalculateHash(KeyType val) -> std::size_t { return std::hash<KeyType>{}(val); }

  std::vector<std::bitset<DENSE_BUCKET_SIZE>> dense_bucket_;
  std::unordered_map<std::uint16_t, std::bitset<OVERFLOW_BUCKET_SIZE>> overflow_bucket_;
  std::uint64_t cardinality_;
};

}  // namespace hyperloglog
