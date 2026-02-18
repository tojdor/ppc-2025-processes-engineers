#include "muhammadkhon_i_jacobi_method/seq/include/ops_seq.hpp"

#include "muhammadkhon_i_jacobi_method/common/include/common.hpp"
#include <cmath>
#include <numeric>
#include <random>
#include <vector>

namespace muhammadkhon_i_jacobi_method {

MuhammadkhonIJacobiMethodSEQ::MuhammadkhonIJacobiMethodSEQ(const InType &in) {
  SetTypeOfTask(GetStaticTypeOfTask());
  GetInput() = in;
  GetOutput() = 0;
}

bool MuhammadkhonIJacobiMethodSEQ::ValidationImpl() {
  n_ = GetInput();
  return n_ > 0;
}

bool MuhammadkhonIJacobiMethodSEQ::PreProcessingImpl() {
  return true;
}

bool MuhammadkhonIJacobiMethodSEQ::RunImpl() {
  GenerateRandomMatrix(n_, A_);
  ComputeRightHandSide(n_, A_, b_);

  x_.assign(n_, 0.0);

  for (int iter = 0; iter < max_iterations_; ++iter) {
    double diff = PerformJacobiIteration(n_, A_, b_, x_);
    if (std::sqrt(diff) < epsilon_) {
      break;
    }
  }

  double sum = std::accumulate(x_.begin(), x_.end(), 0.0);
  GetOutput() = static_cast<int>(std::round(sum));

  return true;
}

bool MuhammadkhonIJacobiMethodSEQ::PostProcessingImpl() {
  return true;
}

void MuhammadkhonIJacobiMethodSEQ::GenerateRandomMatrix(int size, std::vector<std::vector<double>> &matrix) {
  matrix.assign(size, std::vector<double>(size, 0.0));

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<double> dist(1.0, 5.0);

  for (int i = 0; i < size; ++i) {
    double row_sum = 0.0;
    for (int j = 0; j < size; ++j) {
      if (i != j) {
        matrix[i][j] = dist(gen);
        row_sum += std::abs(matrix[i][j]);
      }
    }
    matrix[i][i] = row_sum + dist(gen);
  }
}

void MuhammadkhonIJacobiMethodSEQ::ComputeRightHandSide(int n, const std::vector<std::vector<double>> &a,
                                                        std::vector<double> &b) {
  b.assign(n, 0.0);
  std::vector<double> x_exact(n, 1.0);

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      b[i] += a[i][j] * x_exact[j];
    }
  }
}

double MuhammadkhonIJacobiMethodSEQ::PerformJacobiIteration(int n, const std::vector<std::vector<double>> &a,
                                                            const std::vector<double> &b, std::vector<double> &x) {
  std::vector<double> x_old = x;
  double diff_sq = 0.0;

  for (int i = 0; i < n; ++i) {
    double sum = 0.0;

    for (int j = 0; j < n; ++j) {
      if (i != j) {
        sum += a[i][j] * x_old[j];
      }
    }

    x[i] = (b[i] - sum) / a[i][i];

    double d = x[i] - x_old[i];
    diff_sq += d * d;
  }

  return diff_sq;
}

}  // namespace muhammadkhon_i_jacobi_method
