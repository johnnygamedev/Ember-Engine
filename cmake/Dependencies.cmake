include(FetchContent)

# --- OpenGL loader (glad 2, GL 4.1 core, generated and committed in third_party/glad)
add_library(glad STATIC ${PROJECT_SOURCE_DIR}/third_party/glad/src/gl.c)
target_include_directories(glad SYSTEM PUBLIC ${PROJECT_SOURCE_DIR}/third_party/glad/include)

# --- GLFW: window, input, OpenGL context
if(EMBER_BUILD_SANDBOX)
  set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.5.1
    GIT_SHALLOW    TRUE
    SYSTEM)
  FetchContent_MakeAvailable(glfw)
  find_package(OpenGL REQUIRED)
endif()

# --- GoogleTest
if(EMBER_BUILD_TESTS)
  set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # match MSVC runtime on Windows
  set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.18.0
    GIT_SHALLOW    TRUE
    SYSTEM)
  FetchContent_MakeAvailable(googletest)
endif()
