
cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)

project(LdpcMatrixGenerator C CXX)

set(PROJECT_VERSION 0.1.0)

set(PROJECT_RELEASE 1)
set(PROJECT_DESCRIPTION "A generator and tester for LDPC matrix.")

include(cmake/Deps.cmake)

add_subdirectory(src)
