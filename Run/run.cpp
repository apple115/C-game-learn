#pragma once
#include <vector>

#include "Factory.h"
#include "GameObject.h"
#include "InputDispatcher.h"
#include "SFML/Graphics.hpp"
using namespace std;
using namespace sf;

int main() {
  RenderWindow window(VideoMode::getDesktopMode(), "Booster",
                      sf::Style::Default, sf::State::Fullscreen);
  VertexArray canvas(sf::PrimitiveType::TriangleStrip, 0);

  InputDispather inputDispatcher(&window);

  vector<GameObject> gameOjects;

  Factory factory(&window);

  factory.loadLevel(gameObjects, canvas, inputDispatcher);

  Clock clock;

  const Color BACKGROUND_COLOR(100, 100, 100, 255);

  while (window.isOpen()) {
    float timeTakenInSconds = clock.restart().asSeconds();
    inputDispatcher.dispatchInputEvents();
    window.clear(BACKGROUND_COLOR);
    for (auto& gameObject : gameObjects) {
      gameOjbect.update(timeTaskInSeconds);
    }

    for (auto& gameObject : gameObjects) {
      gameObject.draw(canvas);
    }

    window.display();
  }
  return 0
}
