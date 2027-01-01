#include "Renderer.h"

#include "BlinnPhong.h"
#include "PixelShade.h"

#include "helpers/args.h"
#include "helpers/shapes.h"

#include <chrono>
#include <thread>

int main(int argc, const char* argv[])
{
    args::push(&argc, &argv);

    int width = 60;
    int height = 30;
    int fps = 30;
    bool complexShader = true;
    bool border = true;
    
    for (int i = 0; i < argc; i++)
    {
        width = args::parse<int>(argv[i], "-w=").value_or(width);
        height = args::parse<int>(argv[i], "-h=").value_or(height);
        fps = args::parse<int>(argv[i], "-fps=").value_or(fps);
        
        if (auto s = args::parse<std::string>(argv[i], "-shd="); s.has_value())
        {
            complexShader = std::tolower((*s)[0]) == 'y';
        }
        
        if (auto s = args::parse<std::string>(argv[i], "-brd="); s.has_value())
        {
            border = std::tolower((*s)[0]) == 'y';
        }
    }
    
    auto [twidth, theight] = ftxui::Terminal::Size();

    width = std::clamp(width, 0, twidth);
    height = std::clamp(height, 0, theight);
    fps = std::max(fps, 0);

    if (width == 0)
    {
        width = twidth;
    }

    if (height == 0)
    {
        height = theight;
    }

    Renderer renderer{ width, height };
    Camera& camera = renderer.GetCamera();

    renderer.SetBorder(border);

    Mesh donut = shapes::Torus(1.0f, 0.25f, 100, 100);
    donut.position = { 0.0f, 0.0f, 3.0f };

    std::unique_ptr<Shader> shader = std::make_unique<PixelShade>();

    std::unique_ptr<BlinnPhong> brdf = std::make_unique<BlinnPhong>(camera);
    brdf->diffuseColor = glm::vec3(1.0f, 0.0f, 0.0f);
    brdf->specularColor = glm::vec3(1.0f);
    brdf->specular = 16.0f;

    if (complexShader)
    {
        shader = std::move(brdf);
    }

    renderer.BindShader(std::move(shader));

    float time = 0.0f;
    float lastTime = 0.0f;
    float deltaTime = 0.0f;

    size_t frameCount = 0;

    using namespace std::chrono;

    time_point<steady_clock> start = steady_clock::now();

    while (true)
    {
        time_point<steady_clock> now = steady_clock::now();

        time = std::chrono::duration_cast<nanoseconds>(now - start).count() / static_cast<float>(nanoseconds::period::den);
        deltaTime = time - lastTime;
        lastTime = time;

        donut.rotation.x += 45.0f * deltaTime;
        donut.rotation.y += 90.0f * deltaTime;

        renderer.DrawMesh(donut);
        renderer.Render();

        if (fps)
        {
            time_point<steady_clock> nextTime = start + duration_cast<nanoseconds>(duration<float>(++frameCount * (1.0f / fps)));
            std::this_thread::sleep_until(nextTime);
        }
    }
}