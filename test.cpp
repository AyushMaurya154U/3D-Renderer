#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <iostream>


static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS){
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

int main() {
    std::cout << "Program started\n";

    if (!glfwInit()) {
        std::cout << "GLFW initialization failed\n";
        return -1;
    }

    std::cout << "GLFW initialized\n";

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    GLFWwindow* window = glfwCreateWindow(
        1280, 720,
        "My First Vulkan Window",
        nullptr, nullptr
    );

    if (!window) {
        std::cout << "Window creation failed\n";
        glfwTerminate();
        return -1;
    }

    std::cout << "Window created successfully!\n";

    glfwSetKeyCallback(window, key_callback);


    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

