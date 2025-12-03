cmake_minimum_required(VERSION 3.15)
project(FunctionLibrary)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(GTest REQUIRED)

add_library(FunctionLibrary
    src/TFunction.cpp
    src/IdentFunction.cpp
    src/ConstFunction.cpp
    src/PowerFunction.cpp
    src/ExpFunction.cpp
    src/PolynomialFunction.cpp
    src/SumFunction.cpp
    src/SubtractFunction.cpp
    src/MultiplyFunction.cpp
    src/DivideFunction.cpp
    src/FunctionFactory.cpp
    src/RootFinder.cpp
)

target_include_directories(FunctionLibrary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(main src/main.cpp)
target_link_libraries(main FunctionLibrary)

add_executable(FunctionTests
    tests/test_functions.cpp
)
target_link_libraries(FunctionTests FunctionLibrary GTest::gtest GTest::gtest_main)