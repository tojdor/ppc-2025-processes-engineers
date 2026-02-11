#pragma once

#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "task/include/task.hpp"

namespace muhammadkhon_i_convex_hull_bin {

using InType = std::tuple<int, int, std::vector<int>>;
using OutType = std::vector<std::vector<std::pair<int, int>>>;
using TestType = std::tuple<std::string, std::string, OutType>;
using BaseTask = ppc::task::Task<InType, OutType>;

}  // namespace muhammadkhon_i_convex_hull_bin
