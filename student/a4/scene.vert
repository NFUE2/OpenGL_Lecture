#version 450 core

layout(location = 0) in vec2 aPosition;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec2 aUv;

uniform mat3 uModel, uView, uCameraToClipSpace;
uniform vec2 uUvOffset, uUvScale;

out vec3 vColor;
out vec2 vUv;

void main()
{
    vec3 p = uCameraToClipSpace * uView * uModel * vec3(aPosition, 1.0);

    gl_Position = vec4(p.xy, 0.0, 1.0);
    vColor = aColor;

    // TODO A4.7a: map quad UV to the selected atlas region.
    // Hint: Apply uUvScale and uUvOffset to aUv with GLSL vec2 component-wise multiplication and addition.
    // TODO A4.7a: quad의 UV를 선택한 atlas 영역에 대응시킨다.
    // 힌트: GLSL vec2의 성분별 곱셈과 덧셈으로 aUv에 uUvScale과 uUvOffset을 적용한다.

    vUv = aUv * uUvScale + uUvOffset;
}
