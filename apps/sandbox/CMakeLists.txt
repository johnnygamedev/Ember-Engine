add_executable(ember_sandbox src/main.cpp)
target_link_libraries(ember_sandbox PRIVATE ember::core glad glfw OpenGL::GL)
ember_set_warnings(ember_sandbox)

if(MSVC)
  set_property(DIRECTORY ${PROJECT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ember_sandbox)
endif()
