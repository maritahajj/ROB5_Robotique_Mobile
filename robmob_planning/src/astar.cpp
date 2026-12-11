#include "robmob_planning/astar.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <limits>
#include <queue>

namespace robmob_planning
{

std::vector<GridCell> AStar::getNeighbors(const OccupancyGrid & grid, GridCell cell)
{
  if (!grid.isFree(cell)) {
    return {};
  }

  constexpr std::array<GridCell, 4> offsets{{
    {1, 0}, {-1, 0}, {0, 1}, {0, -1}
  }};

  std::vector<GridCell> neighbors;
  neighbors.reserve(offsets.size());
  for (const GridCell offset : offsets) {
    const GridCell candidate{cell.x + offset.x, cell.y + offset.y};
    if (grid.isFree(candidate)) {
      neighbors.push_back(candidate);
    }
  }
  return neighbors;
}

std::int64_t AStar::heuristic(GridCell cell, GridCell goal)
{
  const auto dx = static_cast<std::int64_t>(cell.x) - goal.x;
  const auto dy = static_cast<std::int64_t>(cell.y) - goal.y;
  return std::abs(dx) + std::abs(dy);
}

std::vector<GridCell> AStar::search(const OccupancyGrid & grid, GridCell start, GridCell goal)
{
  if (!grid.isFree(start) || !grid.isFree(goal)) {
    return {};
  }

  const auto width = static_cast<std::size_t>(grid.width());
  const auto cell_count = width * static_cast<std::size_t>(grid.height());
  const auto index_of = [width](GridCell cell) {
    return static_cast<std::size_t>(cell.y) * width + cell.x;
  };

  struct QueueEntry
  {
    GridCell cell;
    std::int64_t g;
    std::int64_t f;
  };

  const auto higher_priority_cost = [](const QueueEntry & a, const QueueEntry & b) {
    return a.f > b.f;
  };
  std::priority_queue<QueueEntry, std::vector<QueueEntry>, decltype(higher_priority_cost)>
    open(higher_priority_cost);

  std::vector<std::int64_t> best_cost(cell_count, std::numeric_limits<std::int64_t>::max());
  std::vector<std::size_t> parents(cell_count, cell_count);

  const auto start_index = index_of(start);
  const auto goal_index = index_of(goal);
  best_cost[start_index] = 0;
  parents[start_index] = start_index;
  open.push({start, 0, heuristic(start, goal)});

  while (!open.empty()) {
    const QueueEntry current = open.top();
    open.pop();
    const auto current_index = index_of(current.cell);

    if (current.g != best_cost[current_index]) {
      continue;
    }
    if (current_index == goal_index) {
      return reconstructPath(parents, goal_index, width);
    }

    for (const GridCell neighbor : getNeighbors(grid, current.cell)) {
      const auto neighbor_index = index_of(neighbor);
      const auto next_cost = current.g + 1;
      if (next_cost >= best_cost[neighbor_index]) {
        continue;
      }

      best_cost[neighbor_index] = next_cost;
      parents[neighbor_index] = current_index;
      open.push({neighbor, next_cost, next_cost + heuristic(neighbor, goal)});
    }
  }

  return {};
}

std::vector<GridCell> AStar::reconstructPath(
  const std::vector<std::size_t> & parents, std::size_t goal_index, std::size_t width)
{
  std::vector<GridCell> path;
  auto index = goal_index;

  while (true) {
    path.push_back({static_cast<int>(index % width), static_cast<int>(index / width)});
    if (parents[index] == index) {
      break;
    }
    index = parents[index];
  }

  std::reverse(path.begin(), path.end());
  return path;
}

}  // namespace robmob_planning
