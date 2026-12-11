add_library(thermal_indicator STATIC thermal_indicator.c)
target_include_directories(thermal_indicator PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(thermal_indicator PUBLIC qimu::qimu)
