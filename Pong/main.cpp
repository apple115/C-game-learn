#include <SFML/Graphics.hpp>
#include <cstdio>
#include <sstream>

#include "Ball.h"
#include "Bat.h"
int main() {
  VideoMode vm({1920, 1080});

  RenderWindow window(vm, "Pong", Style::Default, State::Windowed);
  int score = 0;
  int lives = 3;

  Bat bat(1920.0f / 2, 1080 - 20);

  Ball ball(1920.0f / 2, 0);

  Font font("fonts/DS-DIGIT.ttf");

  Text hud(font);
  hud.setCharacterSize(75);
  hud.setFillColor(Color::White);
  hud.setPosition({20, 20});

  Clock clock;
  while (window.isOpen()) {
    // handle the  player input
    while (auto event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      }
    }

    if (Keyboard::isKeyPressed(Keyboard::Key::Escape)) {
      window.close();
    }

    if (Keyboard::isKeyPressed(Keyboard::Key::Left)) {
      if (bat.getPosition().position.x > 0) {
        bat.moveLeft();
      }
    } else {
      bat.stopLeft();
    }

    if (Keyboard::isKeyPressed(Keyboard::Key::Right)) {
      if (bat.getPosition().position.x + bat.getPosition().size.x <
          window.getSize().x) {
        bat.moveRight();
      }
    } else {
      bat.stopRight();
    }

    // update the bat,the ball and the HUD
    Time dt = clock.restart();
    bat.update(dt);
    ball.update(dt);

    std::stringstream ss;
    ss << "Score:" << score << " Lives:" << lives;
    hud.setString(ss.str());

    // Handle ball hitting the bottom
    if (ball.getPosition().position.y > window.getSize().y) {
      // reverse the ball direction
      ball.reboundBottom();
      lives--;
      if (lives < 1) {
        score = 0;
        lives = 3;
      }
    }
    if (ball.getPosition().position.y < 0) {
      ball.reboundBatOrTop();
      score++;
    }

    if (ball.getPosition().position.x < 0 ||
        ball.getPosition().position.x + ball.getPosition().size.x >
            window.getSize().x) {
      ball.reboundSides();
    }

    if (ball.getPosition().findIntersection(bat.getPosition())) {
      ball.reboundBatOrTop();
    }

    window.clear();

    // Draw the bat, the  ball at the HUD
    window.draw(hud);
    window.draw(bat.getShape());
    window.draw(ball.getShape());
    window.display();
  }
}
