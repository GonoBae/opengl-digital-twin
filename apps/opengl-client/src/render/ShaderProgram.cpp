#include "ShaderProgram.h"

#include <iostream>
#include <string>

namespace
{
    GLuint CompileShader(GLenum type, const char* source)
    {
        const char* stage =
            type == GL_VERTEX_SHADER ? "Vertex" : "Fragment";

        GLuint shader = glCreateShader(type);

        if (shader == 0)
        {
            std::cerr << stage << " shader creation failed.\n";
            return 0;
        }

        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint compiled = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);

        if (compiled == GL_TRUE)
            return shader;

        // 실패 원인을 드라이버에서 받아 출력
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);

        std::string log(static_cast<std::size_t>(length), '\0');

        if (length > 0)
            glGetShaderInfoLog(shader, length, nullptr, log.data());

        std::cerr << stage << " shader compilation failed:\n"
                  << log.c_str() << '\n';

        glDeleteShader(shader);
        return 0;
    }
}

namespace render
{
    GLuint CreateShaderProgram(
        const char* vertexSource,
        const char* fragmentSource)
    {
        GLuint vertexShader =
            CompileShader(GL_VERTEX_SHADER, vertexSource);

        if (vertexShader == 0)
            return 0;

        GLuint fragmentShader =
            CompileShader(GL_FRAGMENT_SHADER, fragmentSource);

        if (fragmentShader == 0)
        {
            glDeleteShader(vertexShader);
            return 0;
        }

        GLuint program = glCreateProgram();

        if (program == 0)
        {
            std::cerr << "Shader program creation failed.\n";
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
            return 0;
        }

        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);
        glLinkProgram(program);

        GLint linked = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &linked);

        // 링크 후에는 개별 셰이더 객체를 해제할 수 있다.
        glDetachShader(program, vertexShader);
        glDetachShader(program, fragmentShader);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        if (linked == GL_TRUE)
            return program;

        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);

        std::string log(static_cast<std::size_t>(length), '\0');

        if (length > 0)
            glGetProgramInfoLog(program, length, nullptr, log.data());

        std::cerr << "Shader program linking failed:\n"
                  << log.c_str() << '\n';

        glDeleteProgram(program);
        return 0;
    }
}