#include <SFML/Graphics.hpp>
#include <iostream>
#include "complexplane.h"
using namespace sf;
using namespace std;

int main()
{
    int pixelWidth = VideoMode::getDesktopMode().width;
    int pixelHeight = VideoMode::getDesktopMode().height;
    VideoMode vm(pixelWidth, pixelHeight);
    RenderWindow window(vm, "Mandelbrot Set", Style::Default);
    Rainbow plane(pixelWidth, pixelHeight);
    Text text;
    while (window.isOpen())
    {
        ///Input
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        if (event.type == sf::Event::MouseButtonPressed)
        {
            if(event.mouseButton.button == sf::Mouse::Right)
            {
                plane.zoomOut();
                plane.setCenter({ event.mouseButton.x, event.mouseButton.y });
            }
            if(event.type == sf::Event::MouseButtonPressed)
            {
                plane.zoomIn();
                plane.setCenter({ event.mouseButton.x, event.mouseButton.y });
            }
        }
        if (event.type == sf::Event::MouseMoved)
        {
            plane.setMouseLocation({ event.mouseMove.x, event.mouseMove.y });
        }
        
        if (Keyboard::isKeyPressed(Keyboard::Escape))
        {
            window.close();
        }
        ///Update
        plane.updateRender();
        plane.loadText(text);
        ///Draw

        window.clear();
        window.draw(plane);
        window.draw(text);
        window.display();
    }
    return 0;
}
