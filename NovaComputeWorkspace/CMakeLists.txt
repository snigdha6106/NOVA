cmake_minimum_required(VERSION 3.16)

project(
    NovaCompute
    VERSION 1.0.0
    DESCRIPTION "Modular C++ computational library"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(NOVACOMPUTE_BUILD_TESTS "Build tests" ON)
option(NOVACOMPUTE_BUILD_BENCHMARKS "Build benchmarks" ON)
option(NOVACOMPUTE_BUILD_EXAMPLES "Build examples" ON)

add_library(novacompute
    src/core/memory_pool.cpp
    src/core/ring_buffer.cpp
    src/core/lru_cache.cpp
    src/core/bitset.cpp

    src/linalg/matrix.cpp
    src/linalg/vector.cpp
    src/linalg/decomposition.cpp
    src/linalg/statistics.cpp

    src/graph/graph.cpp
    src/graph/traversal.cpp
    src/graph/shortest_path.cpp
    src/graph/mst.cpp
    src/graph/topology.cpp

    src/spatial/aabb.cpp
    src/spatial/octree.cpp
    src/spatial/geometry.cpp
    src/spatial/queries.cpp

    src/crypto/sha256.cpp
    src/crypto/hmac.cpp
    src/crypto/base64.cpp
    src/crypto/merkle.cpp

    src/optimization/objectives.cpp
    src/optimization/gradient_descent.cpp
    src/optimization/adam.cpp
    src/optimization/least_squares.cpp
)

target_include_directories(
    novacompute
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(
    novacompute
    PUBLIC
        cxx_std_17
)

if(NOVACOMPUTE_BUILD_TESTS)
    enable_testing()

    file(GLOB TEST_SOURCES
        tests/*/*.cpp
    )

    add_executable(
        novacompute_tests
        ${TEST_SOURCES}
    )

    target_link_libraries(
        novacompute_tests
        PRIVATE
            novacompute
    )

    add_test(
        NAME NovaComputeTests
        COMMAND novacompute_tests
    )
endif()

if(NOVACOMPUTE_BUILD_BENCHMARKS)
    add_executable(
        novacompute_benchmarks
        benchmarks/main.cpp
    )

    target_link_libraries(
        novacompute_benchmarks
        PRIVATE
            novacompute
    )
endif()

if(NOVACOMPUTE_BUILD_EXAMPLES)
    add_executable(
        novacompute_example
        examples/main.cpp
    )

    target_link_libraries(
        novacompute_example
        PRIVATE
            novacompute
    )
endif()
