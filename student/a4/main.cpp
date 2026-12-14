#include "texture.hpp"

int main(int argc, char** argv)
{
    try
    {
        App app(argc, argv, "A4 - Textured world");

        Program program(
            std::string(SHADER_DIR) + "/scene.vert",
            std::string(SHADER_DIR) + "/scene.frag"
        );

        Mesh house, quad;
        createMesh(house, houseVertices(), houseIndices());
        createTexturedQuad(quad);

        auto world = makeWorld(house);
        Camera camera;

        Texture atlas, checker;
        createTexture(atlas, loadPng(std::string(COURSE_ROOT) + "/assets/atlas.png"));
        createTexture(checker, loadPng(std::string(COURSE_ROOT) + "/assets/checker.png"));

        bool linear = false, repeat = true;
        textureSettings(atlas, linear, false);
        textureSettings(checker, linear, repeat);

        std::vector<Sprite> sprites;

        // TODO A4.8: create two static sprites sharing quad and atlas.
        // Hint: Add Sprite entries with sprites.push_back or vector initialization. Use &quad for the Object mesh and &atlas for the texture.
        // Use different tile numbers (0..7) and positions visible to the initial camera.
        // TODO A4.8: quad와 atlas를 공유하는 정적 스프라이트 두 개를 만든다.
        // 힌트: sprites.push_back 또는 vector 초기화로 Sprite 항목을 추가한다. Object의 메시에는 &quad를, 텍스처에는 &atlas를 사용한다.
        // 서로 다른 타일 번호(0..7)와 처음 카메라에 보이는 위치를 사용한다.

        Sprite s1 { { &quad, { 5, 5 }, 90, { 5, 5 } }, &atlas, 0 };
        Sprite s2 { { &quad, { -5, -5 }, 0, { 3, 1 } }, &atlas, 1 };

        Sprite wrapDemo{{&quad, {0, -1.5f}, 0, {2, 1}}, &checker, 0};

        sprites.push_back(s1);
        sprites.push_back(s2);

        while (app.begin())
        {
            glViewport(0, 0, app.width, app.height);
            updateCamera(camera, app);

            glUseProgram(program.id);
            uploadCamera(program.id, camera, app.width, app.height);

            // TODO A4.9: F toggles filtering for both textures; V toggles checker wrapping.
            // Hint: Use app.pressed(GLFW_KEY_F) / app.pressed(GLFW_KEY_V) to toggle the bool values, then call textureSettings.
            // Apply the new settings with textureSettings; keep atlas wrapping clamped.
            // Use pressed for toggles; down would toggle every frame.
            // Provided: restore color-only mode before drawing the houses.
            // TODO A4.9: F는 두 텍스처의 필터링을 전환하고, V는 checker의 wrap 방식을 전환한다.
            // 힌트: app.pressed(GLFW_KEY_F) / app.pressed(GLFW_KEY_V)로 bool 값을 전환한 뒤 textureSettings를 호출한다.
            // 새 설정은 textureSettings로 적용한다. atlas의 wrap은 clamp로 유지한다.
            // 전환에는 pressed를 사용한다. down을 쓰면 매 프레임 전환된다.
            // 제공됨: 집을 그리기 전에 색만 쓰는 모드로 되돌린다.

            if (app.pressed(GLFW_KEY_F))
            {
                linear = !linear;
            }

            if (app.pressed(GLFW_KEY_V))
            {
                repeat = !repeat;
            }
            textureSettings(atlas, linear, false);
            textureSettings(checker,linear,repeat);

            glProgramUniform1i(program.id, glGetUniformLocation(program.id, "uTextured"), 0);

            for (const auto& o : world)
                drawObject(o, program.id);

            for (const auto& s : sprites)
                drawSprite(s, program.id, atlasRect(s.tile, 4, 2, atlas.width, atlas.height));

            drawSprite(wrapDemo, program.id, {{0, 0}, {3, 3}});

            if (app.pressed(GLFW_KEY_F) || app.pressed(GLFW_KEY_V))
                std::printf(
                    "Filter: %s | checker wrap: %s\n",
                    linear ? "LINEAR" : "NEAREST",
                    repeat ? "REPEAT" : "CLAMP_TO_EDGE"
                );

            app.end();
        }

        return 0;
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
}
