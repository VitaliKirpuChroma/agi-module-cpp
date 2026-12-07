# Builds the module's library, the program and the unit tests (ctest); the
# first build downloads cpp-httplib and nlohmann/json. The program always lands
# at bin/agimodule(.exe), whatever the generator, since module.json runs it.
cmake_minimum_required(VERSION 3.14)
project(agimodule LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

option(AGIMODULE_TESTS "Build the unit tests" ON)

include(FetchContent)

set(HTTPLIB_USE_OPENSSL_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
set(HTTPLIB_USE_ZLIB_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
set(HTTPLIB_USE_BROTLI_IF_AVAILABLE OFF CACHE BOOL "" FORCE)
set(HTTPLIB_INSTALL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(httplib
  URL https://github.com/yhirose/cpp-httplib/archive/refs/tags/v0.18.1.tar.gz)

FetchContent_Declare(json
  URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz)

FetchContent_MakeAvailable(httplib json)

add_library(agimodule_core STATIC
  src/auth.cpp
  src/clock.cpp
  src/config.cpp
  src/http_server.cpp
  src/mcp_server.cpp
  src/note_store.cpp
  src/registry.cpp)
target_include_directories(agimodule_core PUBLIC include)
target_link_libraries(agimodule_core PUBLIC httplib::httplib nlohmann_json::nlohmann_json)
if(MSVC)
  target_compile_options(agimodule_core PUBLIC /utf-8)
  target_compile_definitions(agimodule_core PUBLIC _CRT_SECURE_NO_WARNINGS)
endif()

add_executable(agimodule src/main.cpp)
target_link_libraries(agimodule PRIVATE agimodule_core)

set(BIN ${PROJECT_SOURCE_DIR}/bin)
set_target_properties(agimodule PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${BIN})
foreach(cfg DEBUG RELEASE RELWITHDEBINFO MINSIZEREL)
  set_target_properties(agimodule PROPERTIES RUNTIME_OUTPUT_DIRECTORY_${cfg} ${BIN})
endforeach()

if(AGIMODULE_TESTS)
  enable_testing()
  add_executable(agimodule_tests tests/tests.cpp)
  target_link_libraries(agimodule_tests PRIVATE agimodule_core)
  add_test(NAME unit COMMAND agimodule_tests)
endif()
