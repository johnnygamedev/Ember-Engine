// Ember sandbox: opens a window with an OpenGL 4.1 core context and clears it each frame.
// Esc closes the window. Pass --frames N to exit after N frames (used for smoke tests).

#include <glad/gl.h>  // must come before GLFW so GLFW doesn't pull in system GL headers
#include <GLFW/glfw3.h>

#include <cstdlib>
#include <string_view>

#include "ember/core/log.h"

namespace {

void onGlfwError(int code, const char* description) {
    ember::log::error("GLFW error {}: {}", code, description);
}

void onKey(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

}  // namespace

int main(int argc, char** argv) {
    long maxFrames = -1;  // -1 = run until the window closes
    for (int i = 1; i + 1 < argc; ++i) {
        if (std::string_view(argv[i]) == "--frames") {
            maxFrames = std::strtol(argv[i + 1], nullptr, 10);
        }
    }

    glfwSetErrorCallback(onGlfwError);
    if (glfwInit() != GLFW_TRUE) {
        return EXIT_FAILURE;
    }

    // macOS only exposes OpenGL above 2.1 through a 4.1 core, forward-compatible context.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Ember Sandbox", nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        return EXIT_FAILURE;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetKeyCallback(window, onKey);

    if (gladLoadGL(glfwGetProcAddress) == 0) {
        ember::log::error("Failed to load OpenGL functions");
        glfwDestroyWindow(window);
        glfwTerminate();
        return EXIT_FAILURE;
    }

    ember::log::info("OpenGL {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    ember::log::info("Renderer {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));

    long frame = 0;
    while (glfwWindowShouldClose(window) == GLFW_FALSE && frame != maxFrames) {
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);  // pixels, not points (Retina-safe)
        glViewport(0, 0, width, height);

        glClearColor(0.16f, 0.06f, 0.03f, 1.0f);  // dark ember
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glfwSwapBuffers(window);
        glfwPollEvents();
        ++frame;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
