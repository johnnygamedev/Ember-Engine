include(GoogleTest)

add_executable(ember_core_tests
  core/vec3_tests.cpp
  core/mat4_tests.cpp
 "core/transform_tests.cpp")
target_link_libraries(ember_core_tests PRIVATE ember::core GTest::gtest_main)
ember_set_warnings(ember_core_tests)
gtest_discover_tests(ember_core_tests)
