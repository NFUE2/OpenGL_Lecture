#pragma once

#include "camera.hpp"

struct Texture
{
    GLuint id = 0;
    int width = 0, height = 0;

    Texture() = default;
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    ~Texture() { glDeleteTextures(1, &id); }
};

inline void createTexture(Texture& texture, const Image& image)
{
    texture.width = image.width;
    texture.height = image.height;

    // TODO A4.1: DSA create, allocate one mip level (RGB8), upload RGB/UNSIGNED_BYTE pixels.
    // Hint: Use target=GL_TEXTURE_2D, internalformat=GL_RGB8, format=GL_RGB, and type=GL_UNSIGNED_BYTE. Set RGB row alignment with glPixelStorei(GL_UNPACK_ALIGNMENT, ...) and restore the previous state.
    // glCreateTextures / glTextureStorage2D / glTextureSubImage2D.
    // No mipmaps in this assignment; set a non-mipmap minification filter below.
    // TODO A4.1: DSA로 텍스처를 만들고, mip 레벨 하나(RGB8)를 할당한 뒤, RGB/UNSIGNED_BYTE 픽셀을 업로드한다.
    // 힌트: target=GL_TEXTURE_2D, internalformat=GL_RGB8, format=GL_RGB, type=GL_UNSIGNED_BYTE를 사용한다. glPixelStorei(GL_UNPACK_ALIGNMENT, ...)로 RGB 행 정렬을 설정하고, 업로드 후 이전 상태로 되돌린다.
    // glCreateTextures / glTextureStorage2D / glTextureSubImage2D.
    // 이 과제에서는 mipmap을 쓰지 않는다. 아래에서 mipmap을 쓰지 않는 축소 필터를 설정한다.

    glCreateTextures(GL_TEXTURE_2D,1,&texture.id);
    glTextureStorage2D(texture.id,1,GL_RGB8,texture.width,texture.height);

    GLint prevValue = 0;

    glGetIntegerv(GL_UNPACK_ALIGNMENT,&prevValue);
    glPixelStorei(GL_UNPACK_ALIGNMENT,1);
    glTextureSubImage2D(texture.id,0,0,0, texture.width, texture.height,GL_RGB,GL_UNSIGNED_BYTE,&image.rgb[0]);
    glPixelStorei(GL_UNPACK_ALIGNMENT,prevValue);
}

inline void textureSettings(const Texture& texture, bool linear, bool repeat)
{
    if (!texture.id) return;

    // TODO A4.2: set min/mag filters and S/T wrap with glTextureParameteri.
    // Hint: Set GL_TEXTURE_MIN_FILTER/MAG_FILTER to GL_NEAREST or GL_LINEAR, and GL_TEXTURE_WRAP_S/T to GL_REPEAT or GL_CLAMP_TO_EDGE.
    // F toggles filtering. V toggles wrapping on the separate checker texture.
    // TODO A4.2: glTextureParameteri로 min/mag 필터와 S/T wrap을 설정한다.
    // 힌트: GL_TEXTURE_MIN_FILTER/MAG_FILTER는 GL_NEAREST 또는 GL_LINEAR로, GL_TEXTURE_WRAP_S/T는 GL_REPEAT 또는 GL_CLAMP_TO_EDGE로 설정한다.
    // F는 필터링을 전환한다. V는 별도의 checker 텍스처의 wrap 방식을 전환한다.

    glTextureParameteri(texture.id, GL_TEXTURE_MIN_FILTER,linear ? GL_LINEAR : GL_NEAREST);
    glTextureParameteri(texture.id,GL_TEXTURE_MAG_FILTER,GL_LINEAR);

    glTextureParameteri(texture.id,GL_TEXTURE_WRAP_S, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTextureParameteri(texture.id,GL_TEXTURE_WRAP_T, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
}

inline void createTexturedQuad(Mesh& mesh)
{
    // TODO A4.3: four white vertices with position and UV, six indices; use A1 createMesh.
    // Hint: Use std::vector<Vertex>, std::vector<unsigned>, and createMesh. Vertex field order is x,y,r,g,b,u,v.
    // Bottom vertices have v=1, top vertices v=0 to match the provided PNG loader.
    // TODO A4.3: 위치와 UV를 가진 흰색 정점 4개와 인덱스 6개를 만들고, A1의 createMesh를 사용한다.
    // 힌트: std::vector<Vertex>, std::vector<unsigned>, createMesh를 사용한다. Vertex 필드 순서는 x,y,r,g,b,u,v다.
    // 제공된 PNG 로더에 맞추기 위해 아래쪽 정점은 v=1, 위쪽 정점은 v=0으로 둔다.

    std::vector<Vertex> vertices;

    Vertex v1 = { -0.5,-0.5,1,1,1,0,1 };
    Vertex v2 = { -0.5,0.5,1,1,1,0,0 };
    Vertex v3 = { 0.5,-0.5,1,1,1,1,1 };
    Vertex v4 = { 0.5,0.5,1,1,1,1,0 };

    vertices.push_back(v1);
    vertices.push_back(v2);
    vertices.push_back(v3);
    vertices.push_back(v4);

    std::vector<unsigned int> indices = { 0,3,1,0,2,3 };

    createMesh(mesh,vertices,indices);

    if (!mesh.vao) return;

    // TODO A4.4: connect UV attribute location 2 (two floats) to VBO binding 0.
    // Hint: Use glVertexArrayAttribFormat, glVertexArrayAttribBinding, glEnableVertexArrayAttrib, and offsetof(Vertex, u).
    // Existing position/color attributes come from A1 createMesh.
    // TODO A4.4: UV attribute location 2(float 두 개)를 VBO binding 0에 연결한다.
    // 힌트: glVertexArrayAttribFormat, glVertexArrayAttribBinding, glEnableVertexArrayAttrib, offsetof(Vertex, u)를 사용한다.
    // 기존의 위치/색 attribute는 A1의 createMesh가 이미 연결한다.

    glVertexArrayAttribFormat(mesh.vao,2,2,GL_FLOAT,GL_FALSE,offsetof(Vertex,u));
    glVertexArrayAttribBinding(mesh.vao,2,0);
    glEnableVertexArrayAttrib(mesh.vao,2);
}

struct UvRect
{
    Vec2 offset{0, 0};
    Vec2 scale{1, 1};
};

// Provided: keep LINEAR sampling inside a single atlas tile.
// 제공됨: LINEAR 샘플링이 atlas 타일 하나의 안쪽에서만 일어나도록 한다.
inline UvRect insetTile(UvRect uv, int width, int height)
{
    uv.offset.x += .5f / width;
    uv.offset.y += .5f / height;
    uv.scale.x -= 1.0f / width;
    uv.scale.y -= 1.0f / height;
    return uv;
}

inline UvRect atlasRect(int tile, int columns, int rows, int width, int height)
{
    // TODO A4.5: tile number -> row/column -> UV offset and scale.
    // Hint: Use integer / and % to find the row/column, and floating-point division for UV calculations. Finish with insetTile.
    // Return insetTile(uv, width, height) after computing the tile rectangle.
    // TODO A4.5: 타일 번호 -> 행/열 -> UV offset과 scale.
    // 힌트: 행/열은 정수 /와 %로 구하고, UV 계산에는 실수 나눗셈을 사용한다. 마지막에 insetTile을 적용한다.
    // 타일 사각형을 계산한 뒤 insetTile(uv, width, height)를 반환한다.

    int row = tile / columns;
    int col = tile % columns;

    Vec2 scale = { 1.0f/columns,1.0f/rows };
    Vec2 offset = { col * scale.x,row * scale.y };

    UvRect uvRect = { offset,scale };

    return  insetTile(uvRect, width, height);
    //return {}; // Whole atlas until tile selection is implemented.
               // 타일 선택을 구현하기 전까지는 atlas 전체.
}

struct Sprite
{
    Object object;
    const Texture* texture = nullptr;
    int tile = 0;
};

inline void drawSprite(const Sprite& sprite, GLuint program, UvRect uv)
{
    if (!sprite.texture || !sprite.texture->id) return;

    // TODO A4.6: bind texture to unit 0, connect sampler, upload textured mode and UV rect.
    // Hint: Use glBindTextureUnit, glGetUniformLocation, glProgramUniform1i (sampler and bool), and glProgramUniform2f (UV). The sampler value is a texture unit number, not a texture ID.
    // Reuse drawObject for model upload and indexed drawing.
    // TODO A4.6: 텍스처를 unit 0에 바인딩하고, sampler를 연결하고, 텍스처 모드와 UV 사각형을 업로드한다.
    // 힌트: glBindTextureUnit, glGetUniformLocation, glProgramUniform1i(sampler와 bool), glProgramUniform2f(UV)를 사용한다. sampler 값은 텍스처 ID가 아니라 텍스처 unit 번호다.
    // 모델 행렬 업로드와 인덱스 그리기는 drawObject를 재사용한다.

    glBindTextureUnit(0,sprite.texture->id);

    GLint location = glGetUniformLocation(program,"uTexture");
    glProgramUniform1i(program,location,0);

    GLint texturedLocation = glGetUniformLocation(program,"uTextured");
    glProgramUniform1i(program,texturedLocation,1);

    GLint uvOffsetLocation = glGetUniformLocation(program, "uUvOffset");
    glProgramUniform2f(program,uvOffsetLocation,uv.offset.x,uv.offset.y);

    GLint uvScaleLocation = glGetUniformLocation(program, "uUvScale");
    glProgramUniform2f(program, uvScaleLocation, uv.scale.x, uv.scale.y);

    drawObject(sprite.object, program);
}
