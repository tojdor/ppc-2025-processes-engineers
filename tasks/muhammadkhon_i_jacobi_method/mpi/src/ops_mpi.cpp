#include "muhammadkhon_i_jacobi_method/mpi/include/ops_mpi.hpp"

#include <mpi.h>

#include "muhammadkhon_i_jacobi_method/common/include/common.hpp"
#include <cmath>
#include <random>
#include <vector>

namespace muhammadkhon_i_jacobi_method {

MuhammadkhonIJacobiMethodMPI::MuhammadkhonIJacobiMethodMPI(const InType& in) {
  SetTypeOfTask(GetStaticTypeOfTask());
  GetInput() = in;
  GetOutput() = 0;
}

bool MuhammadkhonIJacobiMethodMPI::ValidationImpl() {
  int rank = 0;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int valid = 0;
  if (rank == 0) {
    valid = (GetInput() > 0) ? 1 : 0;
  }

  MPI_Bcast(&valid, 1, MPI_INT, 0, MPI_COMM_WORLD);
  return valid != 0;
}

bool MuhammadkhonIJacobiMethodMPI::PreProcessingImpl() {
  GetOutput() = 0;
  MPI_Barrier(MPI_COMM_WORLD);
  return true;
}

bool MuhammadkhonIJacobiMethodMPI::RunImpl() {
  int n = GetInput();

  int rank = 0;
  int size = 1;
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);
  MPI_Comm_size(MPI_COMM_WORLD, &size);

  std::vector<int> row_counts(size);
  std::vector<int> row_displs(size);
  std::vector<int> matrix_counts(size);
  std::vector<int> matrix_displs(size);

  ComputeRowDistribution(n, size, row_counts, row_displs, matrix_counts, matrix_displs);

  int local_rows = row_counts[rank];
  int start_row = row_displs[rank];

  std::vector<double> flat_matrix;
  std::vector<double> b;

  if (rank == 0) {
    InitializeMatrixAndVector(flat_matrix, b, n);
  }

  std::vector<double> local_matrix(local_rows * n);
  MPI_Scatterv(flat_matrix.data(), matrix_counts.data(), matrix_displs.data(), MPI_DOUBLE, local_matrix.data(),
               local_rows * n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

  std::vector<double> local_b(local_rows);
  MPI_Scatterv(b.data(), row_counts.data(), row_displs.data(), MPI_DOUBLE, local_b.data(), local_rows, MPI_DOUBLE, 0,
               MPI_COMM_WORLD);

  std::vector<double> x(n, 0.0);
  const double epsilon = 1e-6;
  const int max_iterations = 10000;

  for (int iter = 0; iter < max_iterations; ++iter) {
    std::vector<double> x_old = x;

    std::vector<double> local_x_new(local_rows);

    PerformJacobiIteration(local_rows, start_row, n, local_matrix, local_b, x_old, local_x_new);

    MPI_Allgatherv(local_x_new.data(), local_rows, MPI_DOUBLE, x.data(), row_counts.data(), row_displs.data(),
                   MPI_DOUBLE, MPI_COMM_WORLD);

    double local_diff = ComputeLocalDifference(local_rows, start_row, x, x_old);

    double global_diff = 0.0;
    MPI_Allreduce(&local_diff, &global_diff, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);

    if (std::sqrt(global_diff) < epsilon) {
      break;
    }
  }

  if (rank == 0) {
    GetOutput() = ComputeFinalResult(x, n);
  }

  MPI_Bcast(&GetOutput(), 1, MPI_INT, 0, MPI_COMM_WORLD);
  return true;
}

bool MuhammadkhonIJacobiMethodMPI::PostProcessingImpl() {
  return GetOutput() > 0;
}

void MuhammadkhonIJacobiMethodMPI::ComputeRowDistribution(int n, int size, std::vector<int>& row_counts,
                                                          std::vector<int>& row_displs, std::vector<int>& matrix_counts,
                                                          std::vector<int>& matrix_displs) {
  int row_offset = 0;
  int matrix_offset = 0;

  for (int i = 0; i < size; ++i) {
    int base = n / size;
    int extra = (i < (n % size)) ? 1 : 0;
    int rows = base + extra;

    row_counts[i] = rows;
    row_displs[i] = row_offset;
    matrix_counts[i] = rows * n;
    matrix_displs[i] = matrix_offset;

    row_offset += rows;
    matrix_offset += rows * n;
  }
}

void MuhammadkhonIJacobiMethodMPI::PerformJacobiIteration(int local_rows, int start_row, int n,
                                                          const std::vector<double>& local_matrix,
                                                          const std::vector<double>& local_b,
                                                          const std::vector<double>& x_old,
                                                          std::vector<double>& local_x_new) {
  for (int i = 0; i < local_rows; ++i) {
    int global_i = start_row + i;
    double sum = 0.0;

    for (int j = 0; j < n; ++j) {
      if (j != global_i) {
        sum += local_matrix[(i * n) + j] * x_old[j];
      }
    }

    local_x_new[i] = (local_b[i] - sum) / local_matrix[(i * n) + global_i];
  }
}

double MuhammadkhonIJacobiMethodMPI::ComputeLocalDifference(int local_rows, int start_row,
                                                            const std::vector<double>& x_new,
                                                            const std::vector<double>& x_old) {
  double diff = 0.0;

  for (int i = 0; i < local_rows; ++i) {
    int gi = start_row + i;
    double d = x_new[gi] - x_old[gi];
    diff += d * d;
  }

  return diff;
}

int MuhammadkhonIJacobiMethodMPI::ComputeFinalResult(const std::vector<double>& x, int n) {
  double sum = 0.0;
  for (int i = 0; i < n; ++i) {
    sum += x[i];
  }

  return static_cast<int>(std::round(sum));
}

void MuhammadkhonIJacobiMethodMPI::InitializeMatrixAndVector(std::vector<double>& flat_matrix, std::vector<double>& b,
                                                             int n) {
  flat_matrix.assign(n * n, 0.0);
  b.assign(n, 0.0);

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<double> dist(1.0, 5.0);

  std::vector<double> x_exact(n, 1.0);

  for (int i = 0; i < n; ++i) {
    double row_sum = 0.0;

    for (int j = 0; j < n; ++j) {
      if (i != j) {
        double val = dist(gen);
        flat_matrix[(i * n) + j] = val;
        row_sum += std::abs(val);
      }
    }

    flat_matrix[(i * n) + i] = row_sum + dist(gen);
  }

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      b[i] += flat_matrix[(i * n) + j] * x_exact[j];
    }
  }
}

}  // namespace muhammadkhon_i_jacobi_method
