#include "Renderer.h"

#include <ftxui/dom/elements.hpp>

#include <iostream>

Renderer::Renderer(int width, int height) :
    m_Width(width), m_Height(height), m_AspectRatio(static_cast<float>(width) / static_cast<float>(height * 2)),
    m_Screen(ftxui::Screen::Create(ftxui::Dimension::Fixed(width), ftxui::Dimension::Fixed(height))), m_DepthBuffer(width * height),
    m_Camera(1.0f)
{
#ifdef _WIN32
    m_AspectRatio *= 8.0f / 9.0f; // Fuckass engineers at Microsoft decided that the console font should be 4:9
#endif
}

void Renderer::BindShader(std::unique_ptr<Shader> shader)
{
    m_Shader = std::move(shader);
}

void Renderer::DrawVertex(const Vertex& vertex)
{
    glm::vec2 screenCoord = m_Camera.WorldToScreen(vertex.position);
    screenCoord.y *= m_AspectRatio;

    if (screenCoord.x < -1.0f || screenCoord.x > 1.0f || screenCoord.y < -1.0f || screenCoord.y > 1.0f)
    {
        return;
    }

    glm::vec2 normalizedCoord = (screenCoord + 1.0f) * 0.5f;
    glm::uvec2 pixelCoord((Width() - 1) * normalizedCoord.x, (Height() - 1) * (1.0f - normalizedCoord.y));

    float d = 1.0f / vertex.position.z;

    if (d > m_DepthBuffer[pixelCoord.x + pixelCoord.y * Width()])
    {
        m_DepthBuffer[pixelCoord.x + pixelCoord.y * Width()] = d;
        m_Screen.CellAt(pixelCoord.x, pixelCoord.y) = m_Shader->frag(vertex);
    }
}

void Renderer::DrawMesh(const Mesh& mesh)
{
    for (const Vertex& vertex : mesh.LocalToWorld())
    {
        DrawVertex(vertex);
    }
}

void Renderer::Render()
{
    std::cout << m_Screen.ResetPosition();

    if (m_EnableBorder)
    {
        ftxui::Element border = ftxui::hbox({
            ftxui::text("") | ftxui::border | ftxui::flex
        });

        ftxui::Render(m_Screen, border);
    }

    m_Screen.Print();

    for (size_t y = 0; y < Height(); y++)
    {
        for (size_t x = 0; x < Width(); x++)
        {
            m_Screen.CellAt(x, y) = ftxui::Cell{};
            m_DepthBuffer[x + y * Width()] = 0.0f;
        }
    }
}

void Renderer::SetBorder(bool border)
{
    m_EnableBorder = border;
}