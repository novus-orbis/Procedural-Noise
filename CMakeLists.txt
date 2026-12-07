cmake_minimum_required(VERSION 3.15)
project(ProceduralNoise C)

add_library(ProceduralNoise INTERFACE include/noise.h)

target_compile_features(ProceduralNoise INTERFACE c_std_99)
set_target_properties(ProceduralNoise PROPERTIES C_EXTENSIONS OFF)

target_include_directories(ProceduralNoise INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

include(CTest)

if(BUILD_TESTING)
    add_executable(NoiseImageTests tests/tests.c)
    target_link_libraries(NoiseImageTests PRIVATE ProceduralNoise)

    if(NOT MSVC)
        target_link_libraries(NoiseImageTests PRIVATE m)
    endif()

    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/noise_images")
    add_test(
        NAME NoiseImageTests
        COMMAND NoiseImageTests "${CMAKE_CURRENT_BINARY_DIR}/noise_images"
    )
endif()