#include <gtest/gtest.h>

#include "muhammadkhon_i_jacobi_method/common/include/common.hpp"
#include "muhammadkhon_i_jacobi_method/mpi/include/ops_mpi.hpp"
#include "muhammadkhon_i_jacobi_method/seq/include/ops_seq.hpp"
#include "util/include/perf_test_util.hpp"

namespace muhammadkhon_i_jacobi_method {

class MuhammadkhonIJacobiMethodPerfTests : public ppc::util::BaseRunPerfTests<InType, OutType> {
  const int kCount_ = 2500;
  InType input_data_{};

  void SetUp() override {
    input_data_ = kCount_;
  }

  bool CheckTestOutputData(OutType &output_data) override {
    return input_data_ == output_data;
  }

  InType GetTestInputData() override {
    return input_data_;
  }
};

TEST_P(MuhammadkhonIJacobiMethodPerfTests, RunPerfModes) {
  ExecuteTest(GetParam());
}

const auto kAllPerfTasks =
    ppc::util::MakeAllPerfTasks<InType, MuhammadkhonIJacobiMethodMPI, MuhammadkhonIJacobiMethodSEQ>(
        PPC_SETTINGS_muhammadkhon_i_jacobi_method);

const auto kGtestValues = ppc::util::TupleToGTestValues(kAllPerfTasks);

const auto kPerfTestName = MuhammadkhonIJacobiMethodPerfTests::CustomPerfTestName;

INSTANTIATE_TEST_SUITE_P(RunModeTests, MuhammadkhonIJacobiMethodPerfTests, kGtestValues, kPerfTestName);

}  // namespace muhammadkhon_i_jacobi_method
