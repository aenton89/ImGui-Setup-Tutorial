cmake_minimum_required(VERSION 3.31.6)
project(ImGuiSetupTutorial)

set(CMAKE_CXX_STANDARD 20)



find_package(imgui REQUIRED)
find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glad REQUIRED)



add_executable(ImGuiSetupTutorial
        src/main.cpp
        src/imgui_backends/imgui_impl_glfw.cpp
        src/imgui_backends/imgui_impl_opengl3.cpp
)

target_compile_definitions(ImGuiSetupTutorial PRIVATE
        IMGUI_IMPL_OPENGL_LOADER_GLAD
)

target_link_libraries(ImGuiSetupTutorial PRIVATE
        imgui::imgui
        glfw
        OpenGL::GL
        glad::glad
)

target_include_directories(ImGuiSetupTutorial PRIVATE
        ${imgui_INCLUDE_DIRS}
        src/imgui_backends
)

target_compile_definitions(ImGuiSetupTutorial PRIVATE
        ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets"
)