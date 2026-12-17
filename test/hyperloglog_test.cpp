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

  auto TestInvalidPrecision() -> void
  {
    hyperloglog::HyperLogLog<std::int64_t> invalid(-2);
    invalid.AddElem(42);
    invalid.ComputeCardinality();
    Check(invalid.GetCardinality() == 0, "negative precision should produce an empty HLL");
  }

  auto MakeConcurrentTestValue(int thread_id, int value_id) -> std::string
  {
    return "thread-" + std::to_string(thread_id) + "-value-" + std::to_string(value_id);
  }

  auto TestConcurrentInsertions() -> void
  {
    constexpr int thread_count = 8;
    constexpr int values_per_thread = 1000;
    hyperloglog::HyperLogLog<std::string> concurrent(6);
    std::vector<std::thread> threads;
    for (int thread_id = 0; thread_id < thread_count; ++thread_id)
    {
      threads.emplace_back([&concurrent, thread_id]()
                           {
        for (int value_id = 0; value_id < values_per_thread; ++value_id)
        {
          concurrent.AddElem(MakeConcurrentTestValue(thread_id, value_id));
        }
      });
    }
    for (auto &thread : threads)
    {
      thread.join();
    }
    concurrent.ComputeCardinality();

    hyperloglog::HyperLogLog<std::string> sequential(6);
    for (int thread_id = 0; thread_id < thread_count; ++thread_id)
    {
      for (int value_id = 0; value_id < values_per_thread; ++value_id)
      {
        sequential.AddElem(MakeConcurrentTestValue(thread_id, value_id));
      }
    }
    sequential.ComputeCardinality();
    Check(concurrent.GetCardinality() == sequential.GetCardinality(),
          "parallel inserts should match sequential inserts of the same values");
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

auto main(int argc, char *argv[]) -> int
{
  struct TestCase
  {
    const char *name;
    void (*run)();
  };

  const TestCase tests[] = {
      {"strings", TestStringHyperLogLog},
      {"integers", TestIntegerHyperLogLog},
      {"invalid-precision", TestInvalidPrecision},
      {"concurrent-insertions", TestConcurrentInsertions},
      {"presto-scaffold", TestPrestoScaffoldBuilds},
  };

  if (argc > 2)
  {
    std::cerr << "Usage: hyperloglog_test [test-name]\n";
    return 2;
  }

  try
  {
    int passed = 0;
    for (const auto &test : tests)
    {
      if (argc == 2 && std::string(argv[1]) != test.name)
      {
        continue;
      }
      test.run();
      ++passed;
      std::cout << "Passed: " << test.name << '\n';
    }
    if (passed == 0)
    {
      std::cerr << "Unknown test: " << argv[1] << '\n';
      return 2;
    }
    std::cout << "All selected HyperLogLog tests passed.\n";
    return 0;
  }
  catch (const std::exception &error)
  {
    std::cerr << "Test failure: " << error.what() << '\n';
    return 1;
  }
}