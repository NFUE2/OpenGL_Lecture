#version 450 core

layout(location = 0) in vec2 aPosition;
layout(location = 1) in vec3 aColor;

uniform mat3 uModel;
uniform mat3 uView;
uniform mat3 uCameraToClipSpace;

out vec3 vColor;

void main()
{
    // TODO A3.6: compose CameraToClipSpace * View * Model * localPosition.
    // Hint: Use GLSL mat3 multiplication and vec3(aPosition, 1.0), then write clip coordinates with z = 0 and w = 1 to gl_Position.
    // TODO A3.6: CameraToClipSpace * View * Model * localPosition 을 합성한다.
    // 힌트: GLSL의 mat3 곱셈과 vec3(aPosition, 1.0)을 사용한 뒤, z = 0, w = 1인 clip 좌표를 gl_Position에 기록한다.
    vec3 p = uModel * vec3(aPosition, 1.0); // A2 behavior until camera is implemented.
                                            // 카메라를 구현하기 전까지는 A2와 같은 동작.


    p = uView * p;
    p = uCameraToClipSpace * p;
    gl_Position = vec4(p.xy, 0.0, 1.0);
    vColor = aColor;
}
