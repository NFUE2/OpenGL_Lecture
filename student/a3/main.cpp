#include "camera.hpp"

int main(int argc, char** argv)
{
    try
    {
        App app(argc, argv, "A3 - World and camera");

        Program program(
            std::string(SHADER_DIR) + "/scene.vert",
            std::string(SHADER_DIR) + "/scene.frag"
        );

        Mesh house;
        createMesh(house, houseVertices(), houseIndices());

        auto world = makeWorld(house);
        Camera camera;

        while (app.begin())
        {
            // TODO A3.7: update viewport with framebuffer dimensions and update camera state.
            // Hint: Call glViewport(x, y, width, height) and updateCamera(camera, app).
            // app.width / app.height are refreshed every frame, including after resize.
            // TODO A3.7: framebuffer 크기로 viewport를 갱신하고 카메라 상태를 갱신한다.
            // 힌트: glViewport(x, y, width, height)와 updateCamera(camera, app)를 호출한다.
            // app.width / app.height는 창 크기를 바꾼 뒤를 포함해 매 프레임 갱신된다.
            glViewport(camera.position.x,camera.position.y, camera.position.x + app.width,camera.position.y + app.height);
            updateCamera(camera,app);

            glUseProgram(program.id);
            uploadCamera(program.id, camera, app.width, app.height);

            for (const auto& o : world)
                drawObject(o, program.id);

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
