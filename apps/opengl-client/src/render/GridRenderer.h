#pragma once

#include <glad/gl.h>

namespace render
{
    class GridRenderer
    {
    public:
        GridRenderer() = default;
        ~GridRenderer() { Shutdown(); }

        GridRenderer(const GridRenderer&) = delete;
        GridRenderer& operator=(const GridRenderer&) = delete;

        bool Initialize();
        void Draw(float aspect) const;

        // OpenGL 컨텍스트를 종료하기 전에 호출한다.
        void Shutdown();

    private:
        GLuint program_ = 0;
        GLuint vao_ = 0;
        GLuint vbo_ = 0;

        GLint viewProjectionLocation_ = -1;
        GLsizei vertexCount_ = 0;
    };
}