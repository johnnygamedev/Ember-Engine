// Ember sandbox: opens a window with an OpenGL 4.1 core context and clears it each frame.
// Esc closes the window. Pass --frames N to exit after N frames (used for smoke tests).

#include <glad/gl.h>  // must come before GLFW so GLFW doesn't pull in system GL headers
#include <GLFW/glfw3.h>

#include <cstdlib>
#include <string_view>

#include "ember/core/log.h"
#include "ember/core/math/transform.h"
namespace {

void onGlfwError(int code, const char* description) {
    ember::log::error("GLFW error {}: {}", code, description);
}

void onKey(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}
constexpr const char* kVertexShader = R"(#version 410 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
out vec3 vColor;
uniform mat4 uMvp;
void main() {
    vColor = aColor;
    gl_Position = uMvp * vec4(aPos, 1.0);
}
)";

constexpr const char* kFragmentShader = R"(#version 410 core
in vec3 vColor;
out vec4 fragColor;
void main() {
    fragColor = vec4(vColor, 1.0);
}
)";

GLuint compileShader(GLenum type, const char* source) {
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (ok != GL_TRUE) {
        char message[512] = {};
        glGetShaderInfoLog(shader, sizeof(message), nullptr, message);
        ember::log::error("Shader error: {}", static_cast<const char*>(message));
    }
    return shader;
}

GLuint createProgram() {
    const GLuint vertex = compileShader(GL_VERTEX_SHADER, kVertexShader);
    const GLuint fragment = compileShader(GL_FRAGMENT_SHADER, kFragmentShader);
    const GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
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

    const float vertices[] = {
        // position         // colour
        0.0f,  0.5f,  0.0f, 1.0f, 0.0f, 0.0f,  // top, red
        -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,  // bottom left, green
        0.5f,  -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,  // bottom right, blue
    };

    GLuint vao = 0;
    GLuint vbo = 0;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float),
                          reinterpret_cast<const void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

        const GLuint program = createProgram();
    const GLint mvpLocation = glGetUniformLocation(program, "uMvp");

    long frame = 0;
    while (glfwWindowShouldClose(window) == GLFW_FALSE && frame != maxFrames) {
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);  // pixels, not points (Retina-safe)
        glViewport(0, 0, width, height);

        glClearColor(0.16f, 0.06f, 0.03f, 1.0f);  // dark ember
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        const float time = static_cast<float>(glfwGetTime());
        const float aspect = height > 0 ? static_cast<float>(width) / static_cast<float>(height) : 1.0f;

        const ember::Mat4 model = ember::rotationY(time);
        const ember::Mat4 view = ember::lookAt({0.0f, 0.0f, 2.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});
        const ember::Mat4 projection = ember::perspective(1.0f, aspect, 0.1f, 100.0f);
        const ember::Mat4 mvp = projection * view * model;

        glUseProgram(program);
        glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, mvp.m.data());
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
        ++frame;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}
