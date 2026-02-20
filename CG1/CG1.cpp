#define GLEW_DLL
#define GLFW_DLL

#include <iostream>
#include "GL\glew.h"
#include "GLFW/glfw3.h"

/*инициализация*/
int main() {
    GLFWwindow* window;

    if (!glfwInit()) {
        fprintf(stderr, "error: not running GLFW3.\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 1);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_FALSE);
    // glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_COMPAT_PROFILE);

    window = glfwCreateWindow(512, 512, "Mainwindow", NULL, NULL);

    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;

    GLenum ret = glewInit();
    if (GLEW_OK != ret) {
        fprintf(stderr, "error: %s\n", glewGetErrorString(ret));
        return 1;
    }

    const GLubyte* version_str = glGetString(GL_VERSION);
    const GLubyte* device_str = glGetString(GL_RENDERER);
    fprintf(stdout, "status: using GLEW %s\n", glewGetString(GLEW_VERSION));
    printf("this version openGL running is %s\n", version_str);
    printf("this device openGL running is %s\n", device_str);

    //начало цикла
    while (!glfwWindowShouldClose(window)) {

        glClearColor(0.8, 0.2, 0.7, 1.0);
        glColor3f(0.3, 0.6, 0.1);

        glClear(GL_COLOR_BUFFER_BIT);
        glBegin(GL_QUADS);

        glVertex2f(-0.5f, -0.5f);
        glVertex2f(0.5f, -0.5f);
        glVertex2f(0.5f, 0.5f);
        glVertex2f(-0.5f, 0.5f);

        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}