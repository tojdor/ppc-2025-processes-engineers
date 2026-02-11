#pragma once

#include <utility>
#include <vector>

#include "muhammadkhon_i_convex_hull_bin/common/include/common.hpp"
#include "task/include/task.hpp"

namespace muhammadkhon_i_convex_hull_bin {

class MuhammadkhonIConvexHullBinSEQ : public BaseTask {
 public:
  static constexpr ppc::task::TypeOfTask GetStaticTypeOfTask() {
    return ppc::task::TypeOfTask::kSEQ;
  }
  explicit MuhammadkhonIConvexHullBinSEQ(const InType &in);

 private:
  bool ValidationImpl() override;
  bool PreProcessingImpl() override;
  bool RunImpl() override;
  bool PostProcessingImpl() override;

  static std::vector<std::vector<std::pair<int, int>>> FindConnectedComponents(int width, int height,
                                                                               const std::vector<int> &pixels);
  static std::vector<std::pair<int, int>> ExtractComponent(int start_col, int start_row, const std::vector<int> &pixels,
                                                           std::vector<std::vector<bool>> &visited, int width,
                                                           int height);
  static std::vector<std::pair<int, int>> ConvexHull(std::vector<std::pair<int, int>> pts);
};

}  // namespace muhammadkhon_i_convex_hull_bin
