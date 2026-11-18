include(FetchContent)

# GLFW의 예제·테스트·문서·설치 대상은 제외
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

# GLFW 3.4 소스를 받아 빌드에 포함
FetchContent_Declare(
    glfw
    URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
)

FetchContent_MakeAvailable(glfw)

# 시스템의 OpenGL 개발 라이브러리 찾기
find_package(OpenGL REQUIRED)

# GLAD 소스를 정적 라이브러리로 빌드
add_library(glad STATIC
    "${PROJECT_SOURCE_DIR}/third_party/glad/src/gl.c"
)

# GLAD를 사용하는 대상에도 헤더 경로 전달
target_include_directories(glad PUBLIC
    "${PROJECT_SOURCE_DIR}/third_party/glad/include"
)

# 클라이언트 실행 파일 정의
add_executable(opengl_client
    src/main.cpp
    src/render/ShaderProgram.cpp
    src/render/GridRenderer.cpp
)

target_compile_features(opengl_client PRIVATE cxx_std_17)
set_target_properties(opengl_client PROPERTIES CXX_EXTENSIONS OFF)

target_link_libraries(opengl_client PRIVATE glfw glad OpenGL::GL)

if(MSVC)
    target_compile_options(opengl_client PRIVATE /utf-8)
endif()