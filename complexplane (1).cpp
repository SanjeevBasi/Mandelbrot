#include "complexplane.h"
#include <cmath>
#include <sstream>
#include <complex>
using namespace std;;
using namespace sf;

Rainbow::Rainbow(int pixelWidth, int pixelHeight)
{
    m_pixel_size = {pixelWidth, pixelHeight};
    m_aspectRatio = static_cast<double>(pixelWidth) / pixelHeight;
    m_plane_center = {0, 0};
    m_plane_size = {BASE_WIDTH, BASE_HEIGHT * m_aspectRatio};
    m_zoomCount = 0;
    m_state = State::CALCULATING;
    m_vArray.setPrimitiveType(Points);
    m_vArray.resize(pixelWidth * pixelHeight);
}

void Rainbow::draw(RenderTarget& target, RenderStates states) const
{
    target.draw(m_vArray);
}

void Rainbow::updateRender()
{
    int pixelWidth = m_pixel_size.x;
    int pixelHeight = m_pixel_size.y;

    if (m_state == State::CALCULATING)
    {
        for (int i = 0; i < pixelHeight; i++)
        {
            for (int j = 0; j < pixelWidth; j++)
            {
                m_vArray[j + i * pixelWidth].position = { (float)j, (float)i };
                size_t count = countIterations(mapPixelToCoords({j, i}));
                Uint8 r, g, b;
                iterationsToRGB(count, r, g, b);
                m_vArray[j + i * pixelWidth].color = { r, g, b };
            }
        }
        m_state = State::DISPLAYING;
    }
}

void Rainbow::zoomIn()
{
    m_zoomCount++;
    float xSize = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
    float ySize = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
    m_plane_size = {xSize, ySize};
    m_state = State::CALCULATING;
}

void Rainbow::zoomOut()
{
    m_zoomCount--;
    float xSize = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
    float ySize = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
    m_plane_size = { xSize, ySize };
    m_state = State::CALCULATING;
}

void Rainbow::setCenter(Vector2i mousePixel)
{
    m_plane_center = mapPixelToCoords(mousePixel);
    m_state = State::CALCULATING;
}

void Rainbow::setMouseLocation(Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}

void Rainbow::loadText(Text& text)
{
    if(!font.loadFromFile("AnandaBlackPersonalUseRegular-rg9Rx.ttf"))
    {
        return;
    }

    stringstream ss;
    ss << "Mandelbrot Set\n" 
       << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")\n" 
       << "Cursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")\n" 
       << "Left click zoom in\n"
       << "Right click zoom out\n"; 

    text.setFont(font);
    text.setString(ss.str());
    text.setCharacterSize(30);
    text.setStyle(Text::Regular);
    text.setFillColor(Color::White);
    text.setPosition(20.f, 20.f);
}

size_t Rainbow::countIterations(Vector2f coord)
{
    size_t count = 0;
    complex<double> c(coord.x, coord.y);
    complex<double> z(0.0, 0.0);

    while (abs(z) <= 2.0 && count < MAX_ITER)
    {
        z = z * z + c;
        count++;
    }
    return count;
}

void Rainbow::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
    // black
    if (count == MAX_ITER)
    {
        r = 0;
        g = 0;
        b = 0;
    }
    
    size_t region = MAX_ITER / 5;
    
    // purple
    if (count < region)
    {
        r = 183;
        g = 125;
        b = 216;
    }

    // Turquoise
    else if (count < region * 2)
    {
        r = 125;
        g = 216;
        b = 203;
    }

    // Green
    else if (count < region * 3)
    {
        r = 131;
        g = 216;
        b = 125;
    }

    // Yellow
    else if (count < region * 4)
    {
        r = 215;
        b = 216;
        g = 125;
    }
    
    else
    {
        r = 255;
        g = 0;
        b = 0;
    }

}

Vector2f Rainbow::mapPixelToCoords(Vector2i mousePixel)
{
    Vector2f coord;

    coord.x = ((float)mousePixel.x / m_plane_size.x) * m_plane_size.x 
    + (m_plane_center.x - m_plane_size.x / 2.0f);

    coord.y = (((float)mousePixel.y - m_plane_size.y) / (0.0f - m_plane_size.y)) 
    * m_plane_size.y + (m_plane_center.y - m_plane_size.y / 2.0f);
    return coord;
}