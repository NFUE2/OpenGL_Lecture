#version 450 core

in vec3 vColor;
in vec2 vUv;

uniform sampler2D uTexture;
uniform bool uTextured;

out vec4 fragColor;

void main()
{
    // TODO A4.7b: sample texture when uTextured, otherwise keep the colored houses.
    // Hint: Sample with GLSL texture(uTexture, vUv). Select behavior using uTextured and multiply the sampled color by vColor.
    // TODO A4.7b: uTextured이면 텍스처를 샘플링하고, 아니면 색이 칠해진 집을 그대로 유지한다.
    // 힌트: GLSL의 texture(uTexture, vUv)로 샘플링한다. uTextured로 동작을 고르고, 샘플링한 색에 vColor를 곱한다.

    if(uTextured)
    {
        
        fragColor = texture(uTexture,vUv) * vec4(vColor,1.0);
    }
    else
    {
        fragColor = vec4(vColor, 1.0);
    }
}
