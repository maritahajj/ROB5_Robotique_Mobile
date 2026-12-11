#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace robmob_planning
{

struct GridCell
{
  int x;
  int y;
};

struct WorldPoint
{
  double x;
  double y;
};

class OccupancyGrid
{
public:
  OccupancyGrid(
    int width, int height, double resolution, WorldPoint origin,
    std::vector<std::int8_t> data);

  std::optional<GridCell> worldToGrid(WorldPoint point) const;
  std::optional<WorldPoint> gridToWorld(GridCell cell) const;
  bool isFree(GridCell cell) const;
  int width() const { return width_; }
  int height() const { return height_; }

private:
  bool contains(GridCell cell) const;

  int width_;
  int height_;
  double resolution_;
  WorldPoint origin_;
  std::vector<std::int8_t> data_;
};

}  // namespace robmob_planning
