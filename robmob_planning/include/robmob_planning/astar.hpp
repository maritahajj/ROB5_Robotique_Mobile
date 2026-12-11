#pragma once

#include "robmob_planning/occupancy_grid.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace robmob_planning
{

class AStar
{
public:
  static std::vector<GridCell> getNeighbors(const OccupancyGrid & grid, GridCell cell);
  static std::int64_t heuristic(GridCell cell, GridCell goal);
  static std::vector<GridCell> search(const OccupancyGrid & grid, GridCell start, GridCell goal);

private:
  static std::vector<GridCell> reconstructPath(
    const std::vector<std::size_t> & parents, std::size_t goal_index, std::size_t width);
};

}  // namespace robmob_planning
