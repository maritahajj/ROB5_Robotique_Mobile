#include "robmob_planning/astar.hpp"

#include <gtest/gtest.h>

#include <cstdlib>

namespace robmob_planning
{
namespace
{

void expectValidPath(
  const OccupancyGrid & grid, const std::vector<GridCell> & path,
  GridCell start, GridCell goal, std::size_t expected_cells)
{
  ASSERT_EQ(path.size(), expected_cells);
  EXPECT_EQ(path.front().x, start.x);
  EXPECT_EQ(path.front().y, start.y);
  EXPECT_EQ(path.back().x, goal.x);
  EXPECT_EQ(path.back().y, goal.y);

  for (std::size_t i = 0; i < path.size(); ++i) {
    EXPECT_TRUE(grid.isFree(path[i])) << "Case du chemin : " << i;
    if (i > 0) {
      const int dx = std::abs(path[i].x - path[i - 1].x);
      const int dy = std::abs(path[i].y - path[i - 1].y);
      EXPECT_EQ(dx + dy, 1) << "Deplacement vers la case " << i;
    }
  }
}

TEST(AStarTest, FindsShortestPathOnEmptyGrid)
{
  const OccupancyGrid grid(10, 10, 0.5, {0.0, 0.0}, std::vector<std::int8_t>(100, 0));
  const GridCell start{0, 0};
  const GridCell goal{9, 9};

  expectValidPath(grid, AStar::search(grid, start, goal), start, goal, 19);
}

TEST(AStarTest, GoesAroundOccupiedAndUnknownCells)
{
  std::vector<std::int8_t> data(100, 0);
  for (int y = 0; y < 7; ++y) {
    data[y * 10 + 4] = 100;
  }
  data[7 * 10 + 4] = -1;
  const OccupancyGrid grid(10, 10, 0.5, {0.0, 0.0}, data);
  const GridCell start{1, 1};
  const GridCell goal{7, 1};

  expectValidPath(grid, AStar::search(grid, start, goal), start, goal, 21);
}

TEST(AStarTest, ReturnsEmptyPathWhenGoalIsUnreachable)
{
  std::vector<std::int8_t> data(100, 0);
  for (int y = 0; y < 10; ++y) {
    data[y * 10 + 4] = 100;
  }
  const OccupancyGrid grid(10, 10, 0.5, {0.0, 0.0}, data);

  EXPECT_TRUE(AStar::search(grid, {1, 1}, {7, 1}).empty());
}

TEST(AStarTest, RejectsInvalidStartOrGoal)
{
  std::vector<std::int8_t> data(100, 0);
  data[11] = 100;
  data[12] = -1;
  const OccupancyGrid grid(10, 10, 0.5, {0.0, 0.0}, data);
  const GridCell free{0, 0};

  EXPECT_TRUE(AStar::search(grid, {-1, 0}, free).empty());
  EXPECT_TRUE(AStar::search(grid, free, {10, 0}).empty());
  EXPECT_TRUE(AStar::search(grid, {1, 1}, free).empty());
  EXPECT_TRUE(AStar::search(grid, free, {2, 1}).empty());
}

TEST(AStarTest, ReturnsSingleCellWhenStartEqualsGoal)
{
  const OccupancyGrid grid(10, 10, 0.5, {0.0, 0.0}, std::vector<std::int8_t>(100, 0));
  const GridCell cell{3, 4};

  expectValidPath(grid, AStar::search(grid, cell, cell), cell, cell, 1);
}

}  // namespace
}  // namespace robmob_planning
