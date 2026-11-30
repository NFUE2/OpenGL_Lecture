#version 450 core

layout(location=0) in vec2 aPosition;
layout(location=1) in vec3 aColor;

uniform mat3 uModel;

out vec3 vColor;

void main()
{
    // TODO A2.6: apply model transform to homogeneous local position.
    // Hint: Use GLSL vec3(aPosition, 1.0) and mat3 * vec3. A final component of 0 would discard translation.
    // TODO A2.6: 동차 좌표로 나타낸 로컬 위치에 모델 변환을 적용한다.
    // 힌트: GLSL의 vec3(aPosition, 1.0)과 mat3 * vec3를 사용한다. 마지막 성분이 0이면 이동이 사라진다.
    //gl_Position=vec4(aPosition,0,1);
    vec3 v = uModel * vec3(aPosition,1);
    gl_Position = vec4(v.x,v.y,0,1);
    vColor=aColor;
}
