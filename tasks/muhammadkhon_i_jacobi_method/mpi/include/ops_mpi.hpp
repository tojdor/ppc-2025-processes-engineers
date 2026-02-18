#pragma once

#include <vector>

#include "muhammadkhon_i_jacobi_method/common/include/common.hpp"
#include "task/include/task.hpp"

namespace muhammadkhon_i_jacobi_method {

class MuhammadkhonIJacobiMethodMPI : public BaseTask {
 public:
  static constexpr ppc::task::TypeOfTask GetStaticTypeOfTask() {
    return ppc::task::TypeOfTask::kMPI;
  }

  explicit MuhammadkhonIJacobiMethodMPI(const InType& in);

  bool ValidationImpl() override;
  bool PreProcessingImpl() override;
  bool RunImpl() override;
  bool PostProcessingImpl() override;

  static void InitializeMatrixAndVector(std::vector<double>& flat_matrix, std::vector<double>& b, int n);

  static void ComputeRowDistribution(int n, int size, std::vector<int>& row_counts, std::vector<int>& row_displs,
                                     std::vector<int>& matrix_counts, std::vector<int>& matrix_displs);

  static void PerformJacobiIteration(int local_rows, int start_row, int n, const std::vector<double>& local_matrix,
                                     const std::vector<double>& local_b, const std::vector<double>& x_old,
                                     std::vector<double>& local_x_new);

  static double ComputeLocalDifference(int local_rows, int start_row, const std::vector<double>& x_new,
                                       const std::vector<double>& x_old);

  static int ComputeFinalResult(const std::vector<double>& x, int n);
};

}  // namespace muhammadkhon_i_jacobi_method
