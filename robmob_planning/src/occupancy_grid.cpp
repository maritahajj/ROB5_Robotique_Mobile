#include "robmob_planning/occupancy_grid.hpp"

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

namespace robmob_planning
{

OccupancyGrid::OccupancyGrid(
  int width, int height, double resolution, WorldPoint origin,
  std::vector<std::int8_t> data)
: width_(width),
  height_(height),
  resolution_(resolution),
  origin_(origin),
  data_(std::move(data))
{
  if (width_ <= 0 || height_ <= 0 ||
    !std::isfinite(resolution_) || resolution_ <= 0.0 ||
    !std::isfinite(origin_.x) || !std::isfinite(origin_.y))
  {
    throw std::invalid_argument("Geometrie de grille invalide");
  }

  if (data_.size() != static_cast<std::size_t>(width_) * height_) {
    throw std::invalid_argument("Nombre de cellules incorrect");
  }
}

bool OccupancyGrid::contains(GridCell cell) const
{
  return cell.x >= 0 && cell.x < width_ &&
         cell.y >= 0 && cell.y < height_;
}

std::optional<GridCell> OccupancyGrid::worldToGrid(WorldPoint point) const
{
  const double x = std::floor((point.x - origin_.x) / resolution_);
  const double y = std::floor((point.y - origin_.y) / resolution_);

  if (!(x >= 0.0 && x < width_ && y >= 0.0 && y < height_)) {
    return std::nullopt;
  }

  return GridCell{static_cast<int>(x), static_cast<int>(y)};
}

std::optional<WorldPoint> OccupancyGrid::gridToWorld(GridCell cell) const
{
  if (!contains(cell)) {
    return std::nullopt;
  }

  return WorldPoint{
    origin_.x + (cell.x + 0.5) * resolution_,
    origin_.y + (cell.y + 0.5) * resolution_
  };
}

bool OccupancyGrid::isFree(GridCell cell) const
{
  if (!contains(cell)) {
    return false;
  }

  const auto index = static_cast<std::size_t>(cell.y) * width_ + cell.x;
  return data_[index] == 0;
}

}  // namespace robmob_planning
