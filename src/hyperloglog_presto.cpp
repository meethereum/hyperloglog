#include "hyperloglog/hyperloglog_presto.h"

namespace hyperloglog {

template <typename KeyType>
HyperLogLogPresto<KeyType>::HyperLogLogPresto(std::int16_t n_leading_bits) : cardinality_(0) {
  // TODO: Implement the Presto dense/overflow register representation.
  static_cast<void>(n_leading_bits);
}

template <typename KeyType>
auto HyperLogLogPresto<KeyType>::AddElem(KeyType val) -> void {
  // TODO: Implement Presto register updates.
  static_cast<void>(val);
}

template <typename KeyType>
auto HyperLogLogPresto<KeyType>::ComputeCardinality() -> void {
  // TODO: Implement the Presto cardinality estimator.
}

template class HyperLogLogPresto<std::int64_t>;
template class HyperLogLogPresto<std::string>;

}  // namespace hyperloglog
