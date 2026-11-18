#pragma once

#include <glad/gl.h>

namespace render
{
    // GLAD 초기화 후 호출한다.
    // 성공: 프로그램 ID, 실패: 0
    // 사용이 끝나면 컨텍스트 종료 전에 glDeleteProgram으로 해제한다.
    GLuint CreateShaderProgram(
        const char* vertexSource,
        const char* fragmentSource);
}