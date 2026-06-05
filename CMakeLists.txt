cmake_minimum_required(VERSION 3.20)
project(koillection_cli CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenSSL REQUIRED)

set(ABSL_PROPAGATE_CXX_STD ON)
add_subdirectory(third_party/abseil-cpp)
add_subdirectory(third_party/CLI11)
add_subdirectory(third_party/tomlplusplus)
add_subdirectory(third_party/glaze)

# stb — header-only image decode / resize; no CMakeLists.txt needed.
add_library(stb INTERFACE)
target_include_directories(stb INTERFACE third_party)

add_library(httplib INTERFACE)
target_include_directories(httplib INTERFACE third_party/cpp-httplib)
target_compile_definitions(httplib INTERFACE CPPHTTPLIB_OPENSSL_SUPPORT)
target_link_libraries(httplib INTERFACE OpenSSL::SSL OpenSSL::Crypto)
if(APPLE)
  target_link_libraries(httplib INTERFACE "-framework Security")
endif()

add_library(koillection_lib
  src/auth/auth.cc
  src/config/config.cc
  src/client/http_koillection_client.cc
  src/output/color_display_style.cc
  src/output/plain_display_style.cc
  src/output/text_formatter.cc
  src/output/json_formatter.cc
  src/output/stb_impl.cc
  src/output/sixel_display.cc
  src/commands/collections.cc
  src/commands/items.cc
  src/commands/tags.cc
  src/commands/search.cc
)
target_include_directories(koillection_lib PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(koillection_lib
  PUBLIC
    CLI11::CLI11
    httplib
    tomlplusplus::tomlplusplus
    glaze::glaze
    stb
    absl::status
    absl::statusor
    absl::log
    absl::log_initialize
    absl::strings
)

add_executable(koillection src/main.cc)
target_link_libraries(koillection PRIVATE koillection_lib)

enable_testing()
add_subdirectory(third_party/googletest)
add_subdirectory(tests)
