#include "GridRenderer.h"
#include "GridShaders.h"
#include "ShaderProgram.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

namespace
{
    struct Vertex
    {
        float position[3];
        float color[3];
    };
}

namespace render
{
    bool GridRenderer::Initialize()
    {
        Shutdown();

        program_ = CreateShaderProgram(
            kGridVertexShader,
            kGridFragmentShader);

        if (program_ == 0)
            return false;

        viewProjectionLocation_ =
            glGetUniformLocation(program_, "uViewProjection");

        if (viewProjectionLocation_ < 0)
        {
            std::cerr << "uViewProjection uniform not found.\n";
            Shutdown();
            return false;
        }

        std::vector<Vertex> vertices;

        // 선 하나는 시작점과 끝점, 두 정점으로 구성한다.
        const auto addLine = [&vertices](
            float x0, float y0, float z0,
            float x1, float y1, float z1,
            float r, float g, float b)
        {
            vertices.push_back({{x0, y0, z0}, {r, g, b}});
            vertices.push_back({{x1, y1, z1}, {r, g, b}});
        };

        constexpr float extent = 5.0f;

        // XY 평면에 -5m ~ +5m 범위, 1m 간격의 격자
        for (int i = -5; i <= 5; ++i)
        {
            // 중앙의 두 선은 아래에서 색상 있는 축으로 그린다.
            if (i == 0)
                continue;

            const float p = static_cast<float>(i);

            addLine(
                p, -extent, 0.0f, p, extent, 0.0f,
                0.28f, 0.33f, 0.40f);

            addLine(
                -extent, p, 0.0f, extent, p, 0.0f,
                0.28f, 0.33f, 0.40f);
        }

        // X축: 빨강
        addLine(
            -extent, 0.0f, 0.0f, extent, 0.0f, 0.0f,
            1.0f, 0.25f, 0.20f);

        // Y축: 초록
        addLine(
            0.0f, -extent, 0.0f, 0.0f, extent, 0.0f,
            0.20f, 0.90f, 0.35f);

        // +Z축: 파랑, 원점에서 위로 3m
        addLine(
            0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 3.0f,
            0.25f, 0.55f, 1.0f);

        vertexCount_ = static_cast<GLsizei>(vertices.size());

        glGenVertexArrays(1, &vao_);
        glGenBuffers(1, &vbo_);

        if (vao_ == 0 || vbo_ == 0)
        {
            std::cerr << "Grid buffer creation failed.\n";
            Shutdown();
            return false;
        }

        glBindVertexArray(vao_);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_);

        // CPU의 정점 배열을 GPU 버퍼에 복사
        glBufferData(
            GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
            vertices.data(),
            GL_STATIC_DRAW);

        const GLsizei stride = static_cast<GLsizei>(sizeof(Vertex));

        // 셰이더의 location 0: XYZ 위치
        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE, stride,
            reinterpret_cast<const void*>(offsetof(Vertex, position)));
        glEnableVertexAttribArray(0);

        // 셰이더의 location 1: RGB 색상
        glVertexAttribPointer(
            1, 3, GL_FLOAT, GL_FALSE, stride,
            reinterpret_cast<const void*>(offsetof(Vertex, color)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        return true;
    }

    void GridRenderer::Draw(float aspect) const
    {
        if (program_ == 0 || aspect <= 0.0f)
            return;

        // 수직 시야각 50도 → 라디안
        constexpr float pi = 3.14159265f;
        constexpr float fovY = 50.0f * pi / 180.0f;
        const float f = 1.0f / std::tan(fovY * 0.5f);

        // 원점으로부터 카메라 거리.
        // 세로로 좁은 창에서는 뒤로 물러나 전체 격자를 보여준다.
        const float distance = 16.0f * std::max(1.0f, 1.0f / aspect);

        constexpr float nearPlane = 0.1f;
        const float farPlane = distance + 50.0f;

        // +X, -Y, +Z 방향에서 원점을 바라보는 카메라
        const float a = 1.0f / std::sqrt(2.0f);
        const float b = 1.0f / std::sqrt(6.0f);
        const float c = 1.0f / std::sqrt(3.0f);

        // OpenGL 원근 투영의 깊이 변환 계수
        const float A =
            (farPlane + nearPlane) / (nearPlane - farPlane);

        const float B =
            (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);

        // 원근 투영 × 뷰 행렬. 열 우선 순서.
        const float viewProjection[16] = {
            a * f / aspect, -b * f, A * c, -c,
            a * f / aspect, b * f, -A * c, c,
            0.0f, 2.0f * b * f, A * c, -c,
            0.0f, 0.0f, B - A * distance, distance};

        glUseProgram(program_);

        glUniformMatrix4fv(
            viewProjectionLocation_, 1, GL_FALSE, viewProjection);

        glBindVertexArray(vao_);
        glDrawArrays(GL_LINES, 0, vertexCount_);

        glBindVertexArray(0);
        glUseProgram(0);
    }

    void GridRenderer::Shutdown()
    {
        if (vao_ != 0)
            glDeleteVertexArrays(1, &vao_);

        if (vbo_ != 0)
            glDeleteBuffers(1, &vbo_);

        if (program_ != 0)
            glDeleteProgram(program_);

        vao_ = 0;
        vbo_ = 0;
        program_ = 0;
        viewProjectionLocation_ = -1;
        vertexCount_ = 0;
    }
}