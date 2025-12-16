cmake_minimum_required(VERSION 3.10)
project(Laba_5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(src/include)

add_executable(Laba_5
    src/main.cpp
    src/tests/memory_resource.cpp
)
add_executable(unit_tests
	src/tests/unit.cpp
	src/tests/memory_resource.cpp
	src/tests/vector.cpp
	src/tests/vector_iterator.cpp
)