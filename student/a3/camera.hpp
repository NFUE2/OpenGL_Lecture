#pragma once

#include "objects.hpp"

struct Camera
{
    Vec2 position{};
    float angle = 0;
    float height = 6;
};

inline Mat3 viewMatrix(const Camera& c)
{
    // TODO A3.1: inverse camera pose; inverse rotation after inverse translation.
    // Hint: Reuse A2 rotation, translation, and Mat3 multiplication to construct the inverse camera transform.
    // TODO A3.1: 카메라 pose의 역변환. 역이동을 먼저 적용한 뒤 역회전을 적용한다.
    // 힌트: A2의 rotation, translation, Mat3 곱셈을 재사용하여 카메라 변환의 역변환을 구성한다. 

    return rotation(-c.angle) * translation(-c.position.x, -c.position.y);
}

inline Mat3 cameraToClipSpace(const Camera& c, float aspect)
{
    // TODO A3.2: map the visible camera rectangle to clip-space xy in [-1, 1] with w = 1.
    // Hint: Reuse A2 scaling. Map each camera half-extent to 1 in NDC.
    // TODO A3.2: 카메라에 보이는 사각형 영역을 clip space의 xy [-1, 1] 범위로 대응시킨다. w = 1.
    // 힌트: A2의 scaling을 재사용한다. 카메라의 가로/세로 절반 길이가 각각 NDC에서 1이 되도록 대응시킨다.

    return scaling(2 / (c.height * aspect), 2 / c.height);
}

inline void updateCamera(Camera& c, const App& app)
{
    // TODO A3.3: arrows pan, U/J rotate, =/- zoom, C resets; clamp height to [2, 20].
    // Hint: Use app.down, app.pressed, and app.dt. Limit height with std::clamp or std::min/std::max.
    // Pan in world axes. Camera motion does not edit Object positions.
    // TODO A3.3: 화살표 키로 이동, U/J로 회전, =/-로 줌, C로 초기화한다. height는 [2, 20] 범위로 제한한다.
    // 힌트: app.down, app.pressed, app.dt를 사용한다. height는 std::clamp 또는 std::min/std::max로 제한한다.
    // 이동은 world 축 기준으로 한다. 카메라 이동은 Object의 위치를 수정하지 않는다.

    if (app.dt && app.down(GLFW_KEY_UP))
    {
        c.position.y += 1;
    }
    if (app.dt && app.down(GLFW_KEY_DOWN))
    {
        c.position.y += -1;
    }
    if (app.dt && app.down(GLFW_KEY_LEFT))
    {
        c.position.x += -1;

    }
    if (app.dt && app.down(GLFW_KEY_RIGHT))
    {
        c.position.x += 1;
    }

    if (app.dt && app.down(GLFW_KEY_U))
    {
        c.angle += 1;
    }

    if (app.dt && app.down(GLFW_KEY_J))
    {
        c.angle -= 1;
    }

    if (app.pressed(GLFW_KEY_C))
    {
        c.position.x = 0;
        c.position.y = 0;
        c.angle = 0;
    }

    if (app.dt && app.down(GLFW_KEY_MINUS))
    {
        if (c.height <= 2)
        {
            return;
        }

        c.height -= 1;
    }
    if (app.dt && app.down(GLFW_KEY_EQUAL))
    {
        if (c.height >= 20)
        {
            return;
        }

        c.height += 1;
    }
}

inline std::vector<Object> makeWorld(const Mesh& mesh)
{
    // TODO A3.4: place houses both inside and outside the initial camera view.
    // Hint: Use std::vector<Object> with a shared mesh pointer. Determine the visible region from the initial camera height and aspect ratio.
    // TODO A3.4: 초기 카메라 화면의 안쪽과 바깥쪽 모두에 집을 배치한다.
    // 힌트: 공유 메시 포인터를 가진 std::vector<Object>를 사용한다. 보이는 영역은 초기 카메라 height와 화면 비율(aspect)로 판단한다.

    std::vector<Object> v;
    
    v.push_back({ &mesh, {0.5,0.5},0,{1,1} });
    v.push_back({ &mesh, {-0.5,-0.5},0,{1,1} });
    v.push_back({ &mesh, {1.5,-1.5},0,{1,1} });
    v.push_back({ &mesh, {-1.5,1.5},0,{1,1} });

    //return makeObjects(mesh);
    return v;
}

inline void uploadCamera(GLuint program, const Camera& c, int width, int height)
{
    if (width <= 0 || height <= 0) return;

    // TODO A3.5: compute aspect from framebuffer pixels;
    // Hint: Use viewMatrix, cameraToClipSpace, glGetUniformLocation, and glProgramUniformMatrix3fv. Use floating-point division for aspect and GL_FALSE for transpose.
    // upload uView and uCameraToClipSpace.
    // Matrices are column-major.
    // TODO A3.5: framebuffer 픽셀 크기로 aspect를 계산한다.
    // 힌트: viewMatrix, cameraToClipSpace, glGetUniformLocation, glProgramUniformMatrix3fv를 사용한다. aspect는 실수 나눗셈으로 구하고 transpose에는 GL_FALSE를 사용한다.
    // uView와 uCameraToClipSpace를 업로드한다.
    // 행렬은 열 우선(column-major)이다.

    GLint viewLocation = glGetUniformLocation(program,"uView");
    Mat3 viewM = viewMatrix(c);
    glProgramUniformMatrix3fv(program,viewLocation,1,GL_FALSE, viewM.m.data());

    float aspect = (float)width / height;
    GLint clipLocation = glGetUniformLocation(program, "uCameraToClipSpace");
    Mat3 clipM = cameraToClipSpace(c,aspect);
    glProgramUniformMatrix3fv(program, clipLocation, 1, GL_FALSE, clipM.m.data());
}
