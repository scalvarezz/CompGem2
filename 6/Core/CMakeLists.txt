add_library(DelaunayCore
  src/delaunay.cpp
  include/core/Geometry.h
)

target_include_directories(DelaunayCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
