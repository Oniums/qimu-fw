cmake_minimum_required(VERSION 3.16)
project(qimu VERSION 0.1.0 LANGUAGES C)

add_library(qimu STATIC
    src/drivers/tmp102.c
    src/drivers/gpio_led.c
    src/drivers/spi_id.c
    src/drivers/uart_stream.c
    src/services/hysteresis.c)
add_library(qimu::qimu ALIAS qimu)
target_include_directories(qimu PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(qimu PUBLIC c_std_99)

set(QIMU_SDK_PORT "" CACHE STRING "Optional native SDK port: b91, b85 or mg22")
if(QIMU_SDK_PORT)
    add_subdirectory(ports)
endif()

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR AND NOT CMAKE_CROSSCOMPILING)
    include(CTest)
    add_subdirectory(examples/thermal_indicator)
    add_library(qimu_host_io STATIC ports/host/host_io.c)
    target_include_directories(qimu_host_io PUBLIC ports/host)
    target_link_libraries(qimu_host_io PUBLIC qimu::qimu)
    add_executable(qimu_demo boards/host/main.c)
    target_link_libraries(qimu_demo PRIVATE thermal_indicator qimu_host_io)
    if(BUILD_TESTING)
        add_subdirectory(tests)
    endif()
endif()
