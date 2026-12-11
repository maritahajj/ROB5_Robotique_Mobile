cmake_minimum_required(VERSION 3.8)
project(robmob_planning)

find_package(ament_cmake REQUIRED)

add_library(robmob_planning_core
  src/occupancy_grid.cpp
  src/astar.cpp
)
target_include_directories(robmob_planning_core PUBLIC include)
target_compile_features(robmob_planning_core PUBLIC cxx_std_17)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_astar test/test_astar.cpp)
  target_link_libraries(test_astar robmob_planning_core)
endif()

ament_package()
