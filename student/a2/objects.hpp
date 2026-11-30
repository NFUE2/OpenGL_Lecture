#pragma once

#include "mesh.hpp"

// CPU scene data. Mesh is shared; each Object owns only its transform state.
// CPU 쪽 씬 데이터. Mesh는 공유되며, 각 Object는 자신의 변환 상태만 소유한다.
struct Object
{
    const Mesh* mesh = nullptr;
    Vec2 position{};
    float angle = 0; // radians
                     // 라디안
    Vec2 size{1, 1};
};

inline Mat3 translation(float x, float y)
{
    // TODO A2.1a: homogeneous 2D translation matrix.
    // Hint: Initialize Mat3 with nine entries in braces, written row by row as on paper.
    // TODO A2.1a: 동차 좌표계의 2D 이동 행렬.
    // 힌트: 중괄호 안에 아홉 개의 성분을 종이에 쓰듯 행 단위로 나열하여 Mat3를 초기화한다.

    Mat3 mat = 
        Mat3
        ({
        1,0,x,
        0,1,y,
        0,0,1
        });

    return mat;
}

inline Mat3 rotation(float radians)
{
    // TODO A2.1b: counterclockwise 2D rotation matrix.
    // Hint: Use std::cos(radians), std::sin(radians), and a Mat3 initializer. Write entries row by row.
    // TODO A2.1b: 반시계 방향 2D 회전 행렬.
    // 힌트: std::cos(radians), std::sin(radians)와 Mat3 초기화 구문을 사용한다. 성분은 행 단위로 작성한다.

    float angleS = sin(radians);
    float angleC = cos(radians);

    Mat3 mat =
        Mat3
        ({
        angleC,-angleS,0,
        angleS,angleC,0,
        0,0,1
        });


    return mat;
}

inline Mat3 scaling(float x, float y)
{
    // TODO A2.1c: independent x/y scaling matrix.
    // Hint: Initialize Mat3 with x/y scale factors and the homogeneous coordinate entry. No OpenGL calls are needed here.
    // TODO A2.1c: x/y축을 독립적으로 조절하는 크기 변환 행렬.
    // 힌트: x/y 크기 배율과 동차 좌표 성분으로 Mat3를 초기화한다. 여기서는 OpenGL 호출이 필요 없다.

    Mat3 mat =
        Mat3
        ({
        x,0,0,
        0,y,0,
        0,0,1
        });
    return mat;
}

inline Mat3 modelMatrix(const Object& o, bool useSRT = false)
{
    // TODO A2.2: TRS normally, SRT when useSRT is true.
    // Hint: Reuse translation, rotation, scaling, and Mat3::operator*. A * B applies B first.
    // TODO A2.2: 기본은 TRS, useSRT가 true이면 SRT.
    // 힌트: translation, rotation, scaling, Mat3::operator*를 재사용한다. A * B는 B를 먼저 적용한다.

    Mat3 mat = Mat3::identity();

    if (useSRT)
    {
        mat = mat * scaling(o.size.x, o.size.y);
        mat = mat * rotation(o.angle);
        mat = mat * translation(o.position.x, o.position.y);
    }
    else
    {
        //TRS
        mat = mat * translation(o.position.x, o.position.y);
        mat = mat * rotation(o.angle);
        mat = mat * scaling(o.size.x, o.size.y);
    }

    return mat;
}

inline std::vector<Object> makeObjects(const Mesh& mesh)
{
    // TODO A2.3: create three objects sharing mesh, with distinct position/angle/size.
    // Hint: Add Object{mesh pointer, position, angle, size} entries to std::vector<Object>. A2 positions are not measured in pixels.
    // TODO A2.3: mesh를 공유하면서 위치/각도/크기가 서로 다른 오브젝트 세 개를 만든다.
    // 힌트: std::vector<Object>에 Object{메시 포인터, 위치, 각도, 크기} 항목을 추가한다. A2의 위치는 픽셀 단위가 아니다.

    //return {
    //    {&mesh, {0, 0}, 0, {1, 1}}
    //}; // Prior assignment's single house.
    //   // 이전 과제의 집 한 채.


    std::vector<Object> v;
    v.push_back({ &mesh, {0, 0}, 0,  {1, 1} });
    v.push_back({ &mesh, {0.3, 0}, 1, {1.5, 1.5} });
    v.push_back({ &mesh, {0, 0.3}, 90, {2, 2} });

    return v;
}

inline void updateObject(Object& o, const App& app)
{
    // TODO A2.4: WASD translation, Q/E rotation, Z/X scale, R resets position/angle/size to (0,0)/0/(1,1); use app.dt.
    // Hint: Use app.down(GLFW_KEY_...) for held keys, app.pressed(...) for a new key press, and app.dt for frame time in seconds.
    // Only modify o; do not recreate the VBO or modify shared mesh vertices.
    // TODO A2.4: WASD로 이동, Q/E로 회전, Z/X로 크기 조절, R로 위치/각도/크기를 (0,0)/0/(1,1)로 초기화한다. app.dt를 사용한다.
    // 힌트: 누르고 있는 키에는 app.down(GLFW_KEY_...), 새로 눌린 키에는 app.pressed(...), 초 단위 프레임 시간에는 app.dt를 사용한다.
    // o만 수정한다. VBO를 다시 만들거나 공유 메시의 정점을 수정하지 않는다.

    if (app.pressed(GLFW_KEY_R))
    {
        o.position = { 0,0 };
        o.angle = { 0 };
        o.size = { 1,1 };
    }

    if(app.pressed(GLFW_KEY_Z))
    {
        o.size.x += .1;
        o.size.y += .1;
    }
    else if (app.pressed(GLFW_KEY_X))
    {
        o.size.x -= .1;
        o.size.y -= .1;
    }

    if (app.dt && app.down(GLFW_KEY_W))
    {
        o.position.y += .1;
    }
    else if (app.dt && app.down(GLFW_KEY_A))
    {
        o.position.x -= .1;
    }
    else if (app.dt && app.down(GLFW_KEY_S))
    {
        o.position.y -= .1;
    }
    else if (app.dt && app.down(GLFW_KEY_D))
    {
        o.position.x += .1;
    }

    if (app.dt && app.down(GLFW_KEY_Q))
    {
        o.angle += 1;
    }
    else if (app.dt && app.down(GLFW_KEY_E))
    {
        o.angle -= 1;
    }
}

inline void drawObject(const Object& o, GLuint program, bool useSRT = false)
{
    if (!o.mesh) return;

    // TODO A2.5: compute model matrix and upload uModel
    // Hint: Use the GLint returned by glGetUniformLocation(program, "uModel") with glProgramUniformMatrix3fv(program, location, count, transpose, data). Access matrix data with m.data().
    // (column-major, transpose GL_FALSE).
    // glProgramUniformMatrix3fv uploads to the named program.
    // TODO A2.5: 모델 행렬을 계산하여 uModel에 업로드한다.
    // 힌트: glGetUniformLocation(program, "uModel")이 반환한 GLint를 glProgramUniformMatrix3fv(program, location, count, transpose, data)에 사용한다. 행렬 데이터는 m.data()로 접근한다.
    // (열 우선(column-major), transpose는 GL_FALSE).
    // glProgramUniformMatrix3fv는 지정한 프로그램에 업로드한다.

    Mat3 mat = modelMatrix(o,useSRT);
    GLint location = glGetUniformLocation(program,"uModel");

    glProgramUniformMatrix3fv(program,location,1,GL_FALSE,mat.m.data());

    drawMesh(*o.mesh);
}
