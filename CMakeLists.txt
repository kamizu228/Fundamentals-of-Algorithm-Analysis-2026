cmake_minimum_required(VERSION 3.16)
project(Variant11_KDTree LANGUAGES CXX)

find_package(Boost REQUIRED)

add_executable(kdtree
    main.cpp
    Parser.cpp
    KDTree.cpp
    SetManager.cpp
)

target_compile_features(kdtree PRIVATE cxx_std_17)
target_include_directories(kdtree PRIVATE ${Boost_INCLUDE_DIRS})
