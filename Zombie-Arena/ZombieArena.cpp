#include "ZombieArena.h"

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <sstream>

#include "Bullet.h"
#include "Pickup.h"
#include "TextureHolder.h"
#include "player.h"

using namespace sf;
int main() {
  TextureHolder holder;

  enum class State { PAUSED, LEVELING_UP, GAME_OVER, PLAYING };

  State state = State::GAME_OVER;
  // 清晰度
  Vector2f resolution;
  resolution.x = VideoMode::getDesktopMode().size.x;
  resolution.y = VideoMode::getDesktopMode().size.y;

  RenderWindow window(VideoMode({static_cast<unsigned int>(resolution.x),
                                 static_cast<unsigned int>(resolution.y)}),
                      "Zombie Arena", sf::State::Windowed);

  View mainView(sf::FloatRect({0, 0}, {resolution.x, resolution.y}));

  Clock clock;
  Time gameTimeTotal;

  Vector2f mouseWorldPosition;
  Vector2i mouseScreenPosition;

  Player player;

  IntRect arena;

  VertexArray background;

  Texture textureBackground =
      TextureHolder::GetTexture("graphics/background_sheet.png");

  int numZombies;
  int numZombiesAlive;
  Zombie* zombies = nullptr;

  // 100 bullet should do
  Bullet bullets[100];
  int currentBullet = 0;
  int bulletsSpare = 24;
  // 弹夹
  int bulletsInClip = 6;
  int clipSize = 6;
  float fireRate = 1;
  Time lastPressed;

  window.setMouseCursorVisible(true);
  Sprite spriteCrosshair(TextureHolder::GetTexture("graphics/crosshair.png"));
  spriteCrosshair.setOrigin({25, 25});

  Pickup healthPickup(1);
  Pickup ammoPickup(2);

  int score = 0;
  int hiScore = 0;

  Sprite spriteGameOver(TextureHolder::GetTexture("graphics/background.png"));
  spriteGameOver.setPosition({0, 0});

  View hudView(sf::FloatRect({0, 0}, {1920, 1080}));

  Sprite spriteAmmoIcon(TextureHolder::GetTexture("graphics/ammo_icon.png"));
  spriteAmmoIcon.setPosition({20, 920});

  Font font("fonts/zombiecontrol.ttf");

  // Paused
  Text pausedText(font, "Press Enter \nto continue", 155);
  pausedText.setFillColor(Color::White);
  pausedText.setPosition({400, 400});

  // Game Over
  Text gameOverText(font, "Press Enter to play", 125);
  gameOverText.setFillColor(Color::White);
  gameOverText.setPosition({250, 850});

  // LEVELING up
  Text levelUpText(font);
  levelUpText.setCharacterSize(80);
  levelUpText.setFillColor(Color::White);
  levelUpText.setPosition({150, 250});
  std::stringstream levelUpStream;
  levelUpStream << "1- Increased rate of fire"
                << "\n2- Increased clip size(next reload)"
                << "\n3- Increased max health" << "\n4- Increased run speed"
                << "\n5- More and better health pickups"
                << "\n6- More and better ammo pickups";
  levelUpText.setString(levelUpStream.str());

  // Ammo
  Text ammoText(font);
  ammoText.setCharacterSize(55);
  ammoText.setFillColor(Color::White);
  ammoText.setPosition({200, 980});

  // Score
  Text scoreText(font);
  scoreText.setCharacterSize(55);
  scoreText.setFillColor(Color::White);
  scoreText.setPosition({20, 0});

  // Load the high score from a text file
  std::ifstream inputFile("gamedata/scores.txt");
  if (inputFile.is_open()) {
    inputFile >> hiScore;
    inputFile.close();
  }

  // Hi Score
  Text hiScoreText(font);
  hiScoreText.setCharacterSize(55);
  hiScoreText.setFillColor(Color::White);
  hiScoreText.setPosition({1400, 0});
  std::stringstream s;
  s << "Hi Score:" << hiScore;
  hiScoreText.setString(s.str());

  Text zombiesRemainingText(font);
  zombiesRemainingText.setCharacterSize(55);
  zombiesRemainingText.setFillColor(Color::White);
  zombiesRemainingText.setPosition({1500, 980});
  zombiesRemainingText.setString("Zombies: 100");
  // Wave number
  int wave = 0;
  Text waveNumberText(font);
  waveNumberText.setCharacterSize(55);
  waveNumberText.setFillColor(Color::White);
  waveNumberText.setPosition({1250, 980});
  waveNumberText.setString("Wave: 0");

  // health bar
  RectangleShape healthBar;
  healthBar.setFillColor(Color::Red);
  healthBar.setPosition({450, 980});

  int framesSinceLastHUDUpdate = 0;

  Time timeSinceLastUpdate;

  int fpsMeasurementFrameInterval = 1000;

  // Prepare the hit sound
  SoundBuffer hitBuffer;
  if (!hitBuffer.loadFromFile("sound/hit.wav")) {
    std::cout << "not loadFile hitBuffer";
  }
  Sound hit(hitBuffer);

  SoundBuffer splatBuffer;
  if (!splatBuffer.loadFromFile("sound/splat.wav")) {
    std::cout << "not loadFile splatBuffer";
  }
  Sound splat(splatBuffer);

  SoundBuffer shootBuffer;
  if (!shootBuffer.loadFromFile("sound/shoot.wav")) {
    std::cout << "not loadFile shootBuffer";
  }
  Sound shoot(shootBuffer);

  SoundBuffer reloadBuffer;
  if (!reloadBuffer.loadFromFile("sound/reload.wav")) {
    std::cout << "not loadFile reloadBuffer";
  }
  Sound reload(reloadBuffer);

  SoundBuffer reloadFailBuffer;
  if (!reloadFailBuffer.loadFromFile("sound/reload_failed.wav")) {
    std::cout << "not loadFile reloadFailBuffer";
  }
  Sound reloadFailed(reloadFailBuffer);

  SoundBuffer powerupBuffer;
  if (!powerupBuffer.loadFromFile("sound/powerup.wav")) {
    std::cout << "not load powerupBuffer";
  }
  Sound powerup(powerupBuffer);

  SoundBuffer pickupBuffer;
  if (!pickupBuffer.loadFromFile("sound/pickup.wav")) {
    std::cout << "not load pickupBuffer";
  }
  Sound pickup(pickupBuffer);

  while (window.isOpen()) {
    // Handle input
    while (auto const event = window.pollEvent()) {
      if (event->is<sf::Event::KeyPressed>()) {
        const auto* keyPressed = event->getIf<sf::Event::KeyPressed>();
        if (keyPressed->code == sf::Keyboard::Key::Enter) {
          if (state == State::PLAYING) {
            state = State::PAUSED;
          } else if (state == State::PAUSED) {
            state = State::PLAYING;
            clock.restart();
          } else if (state == State::GAME_OVER) {
            state = State::LEVELING_UP;
            wave = 0;
            score = 0;
            currentBullet = 0;
            bulletsSpare = 24;
            bulletsInClip = 6;
            clipSize = 6;
            fireRate = 1;

            player.resetPlayerStatus();
          }
          if (state == State::PLAYING) {
            if (keyPressed->code == sf::Keyboard::Key::R) {
              if (bulletsSpare >= clipSize) {
                bulletsInClip = clipSize;
                bulletsSpare -= clipSize;
                reload.play();
              } else if (bulletsSpare > 0) {
                bulletsInClip = bulletsSpare;
                bulletsSpare = 0;
                reload.play();
              } else {
                // More hrere soon?
                reloadFailed.play();
              }
            }
          }
        }
      }
    }

    // Handle the player quitting
    if (Keyboard::isKeyPressed(Keyboard::Key::Escape)) {
      window.close();
    }

    if (state == State::PLAYING) {
      if (Keyboard::isKeyPressed(Keyboard::Key::W)) {
        player.moveUp();
      } else {
        player.stopUp();
      }

      if (Keyboard::isKeyPressed(Keyboard::Key::S)) {
        player.moveDown();
      } else {
        player.stopDown();
      }

      if (Keyboard::isKeyPressed(Keyboard::Key::A)) {
        player.moveLeft();
      } else {
        player.stopLeft();
      }

      if (Keyboard::isKeyPressed(Keyboard::Key::D)) {
        player.moveRight();
      } else {
        player.stopRight();
      }

      if (Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
        if (gameTimeTotal.asMilliseconds() - lastPressed.asMilliseconds() >
                1000 / fireRate &&
            bulletsInClip > 0) {
          bullets[currentBullet].shoot(
              player.getCenter().x, player.getCenter().y, mouseWorldPosition.x,
              mouseWorldPosition.y);
          currentBullet++;
          if (currentBullet > 99) {
            currentBullet = 0;
          }
          lastPressed = gameTimeTotal;
          shoot.play();
          bulletsInClip--;
        }
      }
    }

    if (state == State::LEVELING_UP) {
      if (Keyboard::isKeyPressed(Keyboard::Key::Num1)) {
        fireRate++;
        state = State::PLAYING;
      }
      if (Keyboard::isKeyPressed(Keyboard::Key::Num2)) {
        clipSize += clipSize;
        state = State::PLAYING;
      }
      if (Keyboard::isKeyPressed(Keyboard::Key::Num3)) {
        player.upgradeHealth();
        state = State::PLAYING;
      }
      if (Keyboard::isKeyPressed(Keyboard::Key::Num4)) {
        player.upgradeSpeed();
        state = State::PLAYING;
      }
      if (Keyboard::isKeyPressed(Keyboard::Key::Num5)) {
        healthPickup.upgrade();
        state = State::PLAYING;
      }
      if (Keyboard::isKeyPressed(Keyboard::Key::Num6)) {
        ammoPickup.upgrade();
        state = State::PLAYING;
      }
      if (state == State::PLAYING) {
        wave++;

        arena.size.x = 500 * wave;
        arena.size.y = 500 * wave;
        arena.position.x = 0;
        arena.position.y = 0;

        int tileSize = createBackground(background, arena);

        player.spawn(arena, resolution, tileSize);

        // configure the pick-ups
        healthPickup.setArena(arena);
        healthPickup.setArena(arena);

        // Create a horde of zombies
        numZombies = 5 * wave;

        // create a horde of zombies
        numZombies = 100;

        delete[] zombies;
        zombies = createHorde(numZombies, arena);
        numZombiesAlive = numZombies;
        // Play the powerup sound
        powerup.play();

        clock.restart();
      }
    }

    if (state == State::PLAYING) {
      Time dt = clock.restart();

      gameTimeTotal += dt;

      float dtAsSeconds = dt.asSeconds();

      mouseScreenPosition = Mouse::getPosition();

      mouseWorldPosition =
          window.mapPixelToCoords(Mouse::getPosition(), mainView);

      spriteCrosshair.setPosition(mouseWorldPosition);

      player.update(dtAsSeconds, Mouse::getPosition());

      Vector2f playerPosition{player.getCenter()};

      mainView.setCenter(player.getCenter());

      // Loop through each Zombie and update them
      for (int i = 0; i < numZombies; i++) {
        if (zombies[i].isAlive()) {
          zombies[i].update(dtAsSeconds, playerPosition);
        }
      }

      for (int i = 0; i < numZombies; i++) {
        if (bullets[i].isInFlight()) {
          bullets[i].update(dtAsSeconds);
        }
      }

      healthPickup.update(dtAsSeconds);
      ammoPickup.update(dtAsSeconds);

      for (int i = 0; i < 100; i++) {
        for (int j = 0; j < numZombies; j++) {
          if (bullets[i].isInFlight() && zombies[j].isAlive()) {
            if (bullets[j].getPosition().findIntersection(
                    zombies[j].getPosition())) {
              bullets[i].stop();
              if (zombies[j].hit()) {
                score += 10;
                if (score >= hiScore) {
                  hiScore = score;
                }
                numZombiesAlive--;
                if (numZombiesAlive == 0) {
                  state = State::LEVELING_UP;
                }
              }
              splat.play();
            }
          }
        }
      }

      for (int i = 0; i < numZombies; i++) {
        if (player.getPosition().findIntersection(zombies[i].getPosition()) &&
            zombies[i].isAlive()) {
          if (player.hit(gameTimeTotal)) {
            hit.play();
          }
          if (player.getHealth() <= 0) {
            state = State::GAME_OVER;
            std::ofstream outputFIle("gamedate/scores.txt");
            // << writes the data
            outputFIle << hiScore;
            outputFIle.close();
          }
        }
      }
    }

    if (player.getPosition().findIntersection(healthPickup.getPosition()) &&
        healthPickup.isSpawned()) {
      player.increaseHealthLevel(healthPickup.gotIt());
      // Play a sound
      pickup.play();
    }

    if (player.getPosition().findIntersection(ammoPickup.getPosition()) &&
        ammoPickup.isSpawned()) {
      bulletsSpare += ammoPickup.gotIt();
      // Play a sound
      reload.play();
    }

    healthBar.setSize(Vector2f(player.getHealth() * 3, 50));
    framesSinceLastHUDUpdate++;

    if (framesSinceLastHUDUpdate > fpsMeasurementFrameInterval) {
      std::stringstream ssAmmo;
      std::stringstream ssScore;
      std::stringstream ssHiScore;
      std::stringstream ssWave;
      std::stringstream ssZombiesAlive;

      ssAmmo << bulletsInClip << "/" << bulletsSpare;
      ammoText.setString(ssAmmo.str());

      ssScore << "Score:" << score;
      scoreText.setString(ssScore.str());

      ssHiScore << "Hi Score:" << hiScore;
      hiScoreText.setString(ssHiScore.str());

      ssWave << "Wave:" << wave;
      waveNumberText.setString(ssWave.str());

      ssZombiesAlive << "Zombies:" << numZombiesAlive;
      zombiesRemainingText.setString(ssZombiesAlive.str());
      framesSinceLastHUDUpdate = 0;
    }

    /*
      Draw the scene
     */

    if (state == State::PLAYING) {
      window.clear();
      window.setView(mainView);

      window.draw(background, &textureBackground);

      for (int i = 0; i < numZombies; i++) {
        window.draw(zombies[i].getSprite());
      }

      for (int i = 0; i < 100; i++) {
        if (bullets[i].isInFlight()) {
          window.draw(bullets[i].getShape());
        }
      }

      if (ammoPickup.isSpawned()) {
        window.draw(ammoPickup.getSprite());
      }
      if (healthPickup.isSpawned()) {
        window.draw(healthPickup.getSprite());
      }

      window.draw(spriteCrosshair);
      window.draw(player.getSprite());

      window.setView(hudView);
      window.draw(spriteAmmoIcon);
      window.draw(ammoText);
      window.draw(scoreText);
      window.draw(hiScoreText);
      window.draw(healthBar);
      window.draw(waveNumberText);
      window.draw(zombiesRemainingText);
    }

    if (state == State::LEVELING_UP) {
      window.draw(spriteGameOver);
      window.draw(levelUpText);
    }
    if (state == State::PAUSED) {
      window.draw(pausedText);
    }
    if (state == State::GAME_OVER) {
      window.draw(spriteGameOver);
      window.draw(gameOverText);
      window.draw(scoreText);
      window.draw(hiScoreText);
    }
    window.display();
  }
  delete[] zombies;
  return 0;
}
