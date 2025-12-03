cmake_minimum_required(VERSION 3.16)
project(BinTable.Core VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    src/Schema.cpp
    src/Table.cpp
    src/TableEngine.cpp
    src/Api.cpp
)

set(HEADERS
    include/BinTable/Export.h
    include/BinTable/Types.h
    include/BinTable/Schema.h
    include/BinTable/Table.h
    include/BinTable/TableEngine.h
    include/BinTable/Api.h
)

add_library(BinTable.Core SHARED ${SOURCES} ${HEADERS})

target_compile_definitions(BinTable.Core PRIVATE BINTABLE_EXPORTS)

target_include_directories(BinTable.Core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

if(MSVC)
    target_compile_definitions(BinTable.Core PRIVATE UNICODE _UNICODE)
    target_compile_options(BinTable.Core PRIVATE /utf-8 /W4 /wd4251)
endif()

option(BUILD_TESTS "Build test program" ON)
if(BUILD_TESTS)
    add_executable(BinTableTest test/main.cpp)
    target_link_libraries(BinTableTest PRIVATE BinTable.Core)
endif()
