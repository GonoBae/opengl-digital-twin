#include <glad/gl.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <iostream>

#include "render/GridRenderer.h"

int main()
{
    // 초기화와 창 생성 중 발생하는 오류 출력
    glfwSetErrorCallback([](int code, const char* message)
    {
        std::cerr << "GLFW error " << code << ": " << message << '\n';
    });

    if (!glfwInit())
        return 1;

    // OpenGL 3.3 Core 이상을 지원하는 컨텍스트 요청
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(
        1280, 720, "OpenGL Digital Twin", nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);

    // 현재 컨텍스트에서 OpenGL 함수 주소 불러오기
    if (gladLoadGL(glfwGetProcAddress) == 0 || !GLAD_GL_VERSION_3_3)
    {
        std::cerr << "Failed to load OpenGL 3.3 functions.\n";

        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    std::cout << "GLAD: OpenGL 3.3 functions loaded.\n";

    glfwSwapInterval(1); // 수직 동기화 요청

    std::cout << "GLFW: " << glfwGetVersionString() << '\n';
    std::cout << "OpenGL: "
              << reinterpret_cast<const char*>(glGetString(GL_VERSION))
              << '\n';
    std::cout << "Renderer: "
              << reinterpret_cast<const char*>(glGetString(GL_RENDERER))
              << '\n';

    render::GridRenderer grid;

    if(!grid.Initialize())
    {
        std::cerr << "Grid initialization failed.\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    // 앞쪽 선이 뒤쪽 선보다 우선 표시되도록 깊이 검사
    glEnable(GL_DEPTH_TEST);

    std::cout << "Grid ready: 1 m spacing, Z-up.\n";

    while (!glfwWindowShouldClose(window))
    {
        // 키보드·마우스·창 이벤트 처리
        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        if (glfwWindowShouldClose(window))
            break;

        // 창 크기 변경과 디스플레이 배율을 반영한 실제 픽셀 크기
        int width = 0;
        int height = 0;
        glfwGetFramebufferSize(window, &width, &height);

        // 최소화 등으로 그릴 영역이 없으면 잠시 이벤트 대기
        if (width == 0 || height == 0)
        {
            glfwWaitEventsTimeout(0.1);
            continue;
        }

        glViewport(0, 0, width, height);

        // 화면을 짙은 남색으로 지우기
        glClearColor(0.07f, 0.10f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        grid.Draw(static_cast<float>(width) / static_cast<float>(height));

        // 그린 화면을 창에 표시
        glfwSwapBuffers(window);
    }

    grid.Shutdown();

    glfwDestroyWindow(window);
    glfwTerminate();

    std::cout << "Closed normally.\n";
    return 0;
}