add_library(ember_core
  src/log.cpp
)
add_library(ember::core ALIAS ember_core)
target_include_directories(ember_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(ember_core PUBLIC cxx_std_20)
ember_set_warnings(ember_core)
