#pragma once

#include <vector>

#include "muhammadkhon_i_jacobi_method/common/include/common.hpp"
#include "task/include/task.hpp"

namespace muhammadkhon_i_jacobi_method {

class MuhammadkhonIJacobiMethodSEQ : public BaseTask {
 public:
  static constexpr ppc::task::TypeOfTask GetStaticTypeOfTask() {
    return ppc::task::TypeOfTask::kSEQ;
  }

  explicit MuhammadkhonIJacobiMethodSEQ(const InType &in);

  bool ValidationImpl() override;
  bool PreProcessingImpl() override;
  bool RunImpl() override;
  bool PostProcessingImpl() override;

 private:
  std::vector<std::vector<double>> A_;
  std::vector<double> b_;
  std::vector<double> x_;
  int n_{0};
  double epsilon_{1e-6};
  int max_iterations_{10000};

  static void GenerateRandomMatrix(int size, std::vector<std::vector<double>> &matrix);
  static void ComputeRightHandSide(int n, const std::vector<std::vector<double>> &a, std::vector<double> &b);
  static double PerformJacobiIteration(int n, const std::vector<std::vector<double>> &a, const std::vector<double> &b,
                                       std::vector<double> &x);
};

}  // namespace muhammadkhon_i_jacobi_method
