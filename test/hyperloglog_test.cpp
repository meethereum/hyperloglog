#include <cstdint>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "hyperloglog/hyperloglog.h"
#include "hyperloglog/hyperloglog_presto.h"

namespace
{

  auto Check(bool condition, const std::string &message) -> void
  {
    if (!condition)
    {
      throw std::runtime_error(message);
    }
  }

  auto TestStringHyperLogLog() -> void
  {
    hyperloglog::HyperLogLog<std::string> hll(1);
    Check(hll.GetCardinality() == 0, "new string HLL should have cardinality zero");

    hll.AddElem("Welcome to HyperLogLog");
    hll.ComputeCardinality();
    const auto one_value_estimate = hll.GetCardinality();
    hll.AddElem("Welcome to HyperLogLog");
    hll.ComputeCardinality();
    Check(hll.GetCardinality() == one_value_estimate, "adding a duplicate string should not change the estimate");

    const std::vector<std::string> values = {"Andy", "Connor", "J-How", "Kunle", "Lan",
                                             "Prashanth", "William", "Yash", "Yuanxin"};
    for (const auto &value : values)
    {
      hll.AddElem(value);
    }
    hll.ComputeCardinality();
    const auto multiple_values_estimate = hll.GetCardinality();
    Check(multiple_values_estimate >= one_value_estimate, "adding values should not decrease the estimate");
    for (const auto &value : values)
    {
      hll.AddElem(value);
    }
    hll.ComputeCardinality();
    Check(hll.GetCardinality() == multiple_values_estimate, "adding duplicate strings should not change the estimate");
  }

  auto TestIntegerHyperLogLog() -> void
  {
    hyperloglog::HyperLogLog<std::int64_t> hll(3);
    hll.AddElem(0);
    hll.ComputeCardinality();
    const auto zero_value_estimate = hll.GetCardinality();

    for (const std::int64_t value : {10, 122, 200, 911, 999, 1402, 15445, 15645, 123456, 312457})
    {
      hll.AddElem(value);
    }
    hll.ComputeCardinality();
    const auto multiple_values_estimate = hll.GetCardinality();
    Check(multiple_values_estimate >= zero_value_estimate, "adding integers should not decrease the estimate");
    hll.AddElem(0);
    for (const std::int64_t value : {10, 122, 200, 911, 999, 1402, 15445, 15645, 123456, 312457})
    {
      hll.AddElem(value);
    }
    hll.ComputeCardinality();
    Check(hll.GetCardinality() == multiple_values_estimate, "adding duplicate integers should not change the estimate");
  }

  auto TestInvalidPrecisionAndConcurrency() -> void
  {
    hyperloglog::HyperLogLog<std::int64_t> invalid(-2);
    invalid.AddElem(42);
    invalid.ComputeCardinality();
    Check(invalid.GetCardinality() == 0, "negative precision should produce an empty HLL");

    hyperloglog::HyperLogLog<std::string> concurrent(1);
    std::vector<std::thread> threads;
    for (int i = 0; i < 8; ++i)
    {
      threads.emplace_back([&concurrent]()
                           {
      for (int j = 0; j < 1000; ++j) {
        concurrent.AddElem("shared value");
      } });
    }
    for (auto &thread : threads)
    {
      thread.join();
    }
    concurrent.ComputeCardinality();
    hyperloglog::HyperLogLog<std::string> sequential(1);
    sequential.AddElem("shared value");
    sequential.ComputeCardinality();
    Check(concurrent.GetCardinality() == sequential.GetCardinality(),
          "concurrent inserts should match a sequential insert of the same value");
  }

  auto TestPrestoScaffoldBuilds() -> void
  {
    // The Presto implementation is intentionally pending; this verifies its API links.
    hyperloglog::HyperLogLogPresto<std::string> presto(2);
    presto.AddElem("pending implementation");
    presto.ComputeCardinality();
    Check(presto.GetCardinality() == 0, "pending Presto scaffold should retain its initial value");
  }

} // namespace

auto main() -> int
{
  try
  {
    TestStringHyperLogLog();
    TestIntegerHyperLogLog();
    TestInvalidPrecisionAndConcurrency();
    TestPrestoScaffoldBuilds();
    std::cout << "All standalone HyperLogLog tests passed.\n";
    return 0;
  }
  catch (const std::exception &error)
  {
    std::cerr << "Test failure: " << error.what() << '\n';
    return 1;
  }
}