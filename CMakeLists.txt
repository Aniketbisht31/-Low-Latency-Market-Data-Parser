cmake_minimum_required(VERSION 3.10)
project(HFTParser)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -flto -DNDEBUG")

find_package(Boost REQUIRED COMPONENTS system)
include_directories(${Boost_INCLUDE_DIRS} src/ ${CMAKE_CURRENT_BINARY_DIR})

# FlatBuffers generation
find_program(FLATC NAMES flatc)
if(FLATC)
    add_custom_command(
        OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/flatc_schema_generated.h
        COMMAND ${FLATC} --cpp -o ${CMAKE_CURRENT_BINARY_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/flatc_schema.fbs
        DEPENDS flatc_schema.fbs
    )
endif()

add_executable(parser src/main.cpp src/benchmark.cpp ${CMAKE_CURRENT_BINARY_DIR}/flatc_schema_generated.h)
target_link_libraries(parser Boost::system pthread)
