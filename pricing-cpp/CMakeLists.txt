cmake_minimum_required(VERSION 3.20)
project(qnm_pricing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB QNM_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_library(qnmprice SHARED ${QNM_SOURCES} src/capi/qnm_price_capi.cpp)
target_include_directories(qnmprice PUBLIC include)
find_package(ODBC REQUIRED)
target_link_libraries(qnmprice PRIVATE ODBC::ODBC)

if (WIN32)
  add_library(qnmprice_win SHARED src/dll/qnm_price_dll.cpp)
  target_link_libraries(qnmprice_win PRIVATE ODBC::ODBC)
endif()
