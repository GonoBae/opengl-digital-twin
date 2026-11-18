#pragma once

namespace render
{
    // 정점 셰이더: 3D 위치를 화면에 투영할 좌표로 변환
    inline constexpr char kGridVertexShader[] = R"glsl(
#version 330 core

layout(location = 0) in vec3 aPosition;
layout(location = 1) in vec3 aColor;

uniform mat4 uViewProjection;

out vec3 vColor;

void main()
{
    gl_Position = uViewProjection * vec4(aPosition, 1.0);
    vColor = aColor;
}
)glsl";

    // 프래그먼트 셰이더: 전달받은 색상 출력
    inline constexpr char kGridFragmentShader[] = R"glsl(
#version 330 core

in vec3 vColor;

out vec4 fragColor;

void main()
{
    fragColor = vec4(vColor, 1.0);
}
)glsl";
}