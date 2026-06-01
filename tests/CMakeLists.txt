add_executable(koillection_tests
  commands/collections_test.cc
)
target_include_directories(koillection_tests PRIVATE ${CMAKE_SOURCE_DIR}/tests)
target_link_libraries(koillection_tests
  PRIVATE
    koillection_lib
    GTest::gtest_main
    GTest::gmock
)
include(GoogleTest)
gtest_discover_tests(koillection_tests)
