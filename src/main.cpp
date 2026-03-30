#include <stdexcept>
#include <cstdio>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "glad/glad.h"
#include "GLFW/glfw3.h"



// helper functions to debloat and make main more readable
void shutdown(GLFWwindow *window)  {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
}

void init(const char* glsl_version, GLFWwindow *window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);
}

void new_frame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void render() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// here you put whatever you want ImGui to draw
void update() {
    // test window
    ImGui::Begin("Test Window");
    ImGui::Text("ImGui!");

    static float value = 0.5f;
    ImGui::SliderFloat("value", &value, 0.0f, 1.0f);

    if (ImGui::Button("Test Press"))
        printf("Klik!\n");

    ImGui::End();
}



int main() {
    // setup glfw + open gl
    if (!glfwInit())
        return 1;

    // GL 3.0 + GLSL
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    // create window
    GLFWwindow* window = glfwCreateWindow(1280, 720, "ImGui Test", nullptr, nullptr);
    if (window == nullptr)
        return 1;

    glfwMakeContextCurrent(window);
    // vsync
    glfwSwapInterval(1);

    // glad
    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
        throw std::runtime_error("Failed to initialize OpenGL context");

    int screen_width, screen_height;
    glfwGetWindowSize(window, &screen_width, &screen_height);
    glViewport(0, 0, screen_width, screen_height);
    glClearColor(0.3f, 0.3f, 0.3f, 1.0f);



    init(glsl_version, window);

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        // clearing the screen
        glClear(GL_COLOR_BUFFER_BIT);

        new_frame();
        update();
        render();

        glfwSwapBuffers(window);
    }

    shutdown(window);
}