#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <sstream>

using namespace sf;

void updateBranches(int seed);
const int NUM_BRANCHES = 6;
const int NUM_CLOUDS = 3;

std::unique_ptr<sf::Sprite> branches[NUM_BRANCHES];
std::unique_ptr<sf::Sprite> clouds[NUM_CLOUDS];

enum class side { LEFT, RIGHT, NONE };
side branchPositions[NUM_BRANCHES];

int main() {
  VideoMode vm(Vector2u{1920, 1080});
  RenderWindow window(vm, "Timer!!");

  Texture textureBackground;
  if (!textureBackground.loadFromFile("graphics/background.png")) {
    return -1;
  }

  Sprite spriteBackground(textureBackground);
  spriteBackground.setPosition({0, 0});

  const float TREE_HORIZONTAL_POSITION = 810;
  const float TREE_VERTICAL_POSITION = 0;

  Texture textureTree;
  if (!textureTree.loadFromFile("graphics/tree.png")) {
    std::cout << "Not add png";
  }

  Sprite spriteTree(textureTree);
  spriteTree.setPosition({TREE_HORIZONTAL_POSITION, TREE_VERTICAL_POSITION});

  Texture textureBee;
  if (!textureBee.loadFromFile("graphics/bee.png")) {
    std::cout << "not add bee png";
  }

  Sprite spriteBee(textureBee);
  spriteBee.setPosition({0, 800});

  bool beeActive = false;
  float beeSpeed = 0.0f;

  Texture textureCloud;
  if (!textureCloud.loadFromFile("graphics/cloud.png")) {
    std::cout << " not add cloud.png";
  }

  bool cloudsActive[NUM_CLOUDS];
  float cloudSpends[NUM_CLOUDS];
  for (int i = 0; i < NUM_CLOUDS; i++) {
    clouds[i] = std::make_unique<sf::Sprite>(textureCloud);
    clouds[i]->setPosition({-300, i * 150.0f});
    cloudsActive[i] = false;
    cloudSpends[i] = 0;
  }

  Clock clock;

  RectangleShape timeBar;
  float timeBarStartWidth = 400;
  float timeBarHeight = 80;

  timeBar.setSize(Vector2f{timeBarStartWidth, timeBarHeight});
  timeBar.setFillColor(Color::Red);
  timeBar.setPosition({(1920.0f / 2) - timeBarStartWidth / 2, 980});
  Time gameTimeTotal;
  float timeRemaining = 6.0f;
  float timeBarWithPerSecond = timeBarStartWidth / timeRemaining;

  bool paused = true;

  int score = 0;

  Font font("fonts/KOMIKAP_.ttf");

  Text messageText(font, "Press Enter to start!", 75);
  Text scoreText(font, "Score = 0", 100);
  messageText.setFillColor(Color::White);
  scoreText.setFillColor(Color::White);

  FloatRect textRect = messageText.getLocalBounds();
  messageText.setOrigin({textRect.position.x + textRect.size.x / 2.0f,
                         textRect.position.y + textRect.size.y / 2.0f});
  messageText.setPosition({1920 / 2.0f, 1080 / 2.0f});
  scoreText.setPosition({20, 20});

  Texture textureBranch;
  if (!textureBranch.loadFromFile("graphics/branch.png")) {
    std::cout << "not add branch.png";
  }

  for (int i = 0; i < NUM_BRANCHES; i++) {
    branches[i] = std::make_unique<sf::Sprite>(textureBranch);
    branches[i]->setPosition({-2000, -2000});
    branches[i]->setOrigin({220, 20});
  }
  updateBranches(1);
  updateBranches(2);
  updateBranches(3);
  updateBranches(4);
  updateBranches(5);

  Texture texturePlayer;
  if (!texturePlayer.loadFromFile("graphics/player.png")) {
    std::cout << "not add player.png";
  }
  Sprite spritePlayer(texturePlayer);
  spritePlayer.setPosition({580, 720});

  side playerSide = side::LEFT;

  Texture textureRIP;
  if (!textureRIP.loadFromFile("graphics/rip.png")) {
    std::cout << "not add rip.png";
  }

  Sprite spriteRIP(textureRIP);
  spriteRIP.setPosition({600, 860});

  Texture textureAxe;
  if (!textureAxe.loadFromFile("graphics/axe.png")) {
    std::cout << "not add axe.png";
  }
  Sprite spriteAxe(textureAxe);
  spriteAxe.setPosition({700, 830});

  const float AXE_POSITION_LEFT = 700;
  const float AXE_POSITION_RIGHT = 1075;

  Texture textureLog;
  if (!textureLog.loadFromFile("graphics/log.png")) {
    std::cout << "not add log.png";
  }

  Sprite spriteLog(textureLog);
  spriteLog.setPosition({810, 720});
  bool logActive = false;
  float logSpeedX = 1000;
  float logSpeedY = -1500;

  // Control the player input
  bool acceptInput = false;
  // Prepare the sound
  SoundBuffer chopBuffer;
  if (!chopBuffer.loadFromFile("sound/chop.wav")) {
    std::cout << "didn't load chop.wav";
  }

  Sound chop(chopBuffer);
  SoundBuffer deathBuffer;
  if (!deathBuffer.loadFromFile("sound/death.wav")) {
    std::cout << "not load death.wav";
  }
  Sound death(deathBuffer);
  // out of time
  SoundBuffer ootBuffer;
  if (!ootBuffer.loadFromFile("sound/out_of_time.wav")) {
    std::cout << "not add out_of_time.wav";
  }
  Sound outOfTime(ootBuffer);

  while (window.isOpen()) {
    // check all the window's events that were triggered since the last
    // iteration of the loop
    while (const auto event = window.pollEvent()) {
      if (event->is<sf::Event::KeyReleased>() && !paused) {
        acceptInput = true;
        spriteAxe.setPosition({2000, spriteAxe.getPosition().y});
      }
    }
    if (Keyboard::isKeyPressed(Keyboard::Key::Escape)) {
      window.close();
    }
    if (Keyboard::isKeyPressed(Keyboard::Key::Enter)) {
      paused = false;
      score = 0;
      timeRemaining = 6;

      for (int i = 1; i < NUM_BRANCHES; i++) {
        branchPositions[i] = side::NONE;
      }
      spriteRIP.setPosition({670, 2000});
      spritePlayer.setPosition({580, 720});
      acceptInput = true;
    }

    if (acceptInput) {
      if (Keyboard::isKeyPressed(Keyboard::Key::Right)) {
        playerSide = side::RIGHT;

        score++;
        timeRemaining += (2.0f / score) + .15f;
        spriteAxe.setPosition({AXE_POSITION_RIGHT, spriteAxe.getPosition().y});
        spritePlayer.setPosition({1200, 720});

        updateBranches(score);

        spriteLog.setPosition({810, 720});
        logSpeedX = -500;
        logActive = true;
        acceptInput = false;
        // Play a chop sound
        chop.play();
      }
      if (Keyboard::isKeyPressed(Keyboard::Key::Left)) {
        playerSide = side::LEFT;

        score++;

        timeRemaining += (2.0 / score) + .15;
        spriteAxe.setPosition({AXE_POSITION_LEFT, spriteAxe.getPosition().y});
        spritePlayer.setPosition({520, 720});

        updateBranches(score);

        spriteLog.setPosition({810, 720});
        logSpeedX = -500;
        logActive = true;
        acceptInput = false;
      }
    }

    window.clear();

    if (!paused) {
      Time dt = clock.restart();

      timeRemaining -= dt.asSeconds();

      timeBar.setSize(
          Vector2f(timeBarWithPerSecond * timeRemaining, timeBarHeight));

      if (timeRemaining <= 0.0f) {
        // Pause the game
        paused = true;

        messageText.setString("Out of time!!");
        FloatRect textRect = messageText.getLocalBounds();
        messageText.setOrigin(
            {textRect.position.x + textRect.size.x / 2.0f,
             textRect.position.y + textRect.position.y / 2.0f});

        messageText.setPosition({1920 / 2.0f, 1080 / 2.0f});
        outOfTime.play();
      }

      if (!beeActive) {
        srand((int)time(0));
        beeSpeed = (rand() % 200) + 200;

        srand((int)time(0) * 10);
        float height = (rand() % 500) + 500;
        spriteBee.setPosition({2000, height});
        beeActive = true;
      } else {
        spriteBee.setPosition(
            {spriteBee.getPosition().x - (beeSpeed * dt.asSeconds()),
             spriteBee.getPosition().y});
        if (spriteBee.getPosition().x < -100) {
          beeActive = false;
        }
      }
      for (int i = 0; i < NUM_CLOUDS; i++) {
        if (!cloudsActive[i]) {
          srand((int)time(0) * 10);
          cloudSpends[i] = (rand() % 200);

          srand((int)time(0) * 10);
          float height = (rand() % 150);
          clouds[i]->setPosition({-200, height});
          cloudsActive[i] = true;
        } else {
          clouds[i]->setPosition(
              {clouds[i]->getPosition().x + (cloudSpends[i] * dt.asSeconds()),
               clouds[i]->getPosition().y});
          if (clouds[i]->getPosition().x > 1920) {
            cloudsActive[i] = false;
          }
        }
      }

      // if (!cloud1Active) {
      //   srand((int)time(0) * 10);
      //   cloud1Speed = (rand() % 200);

      //   srand((int)time(0) * 10);
      //   float height = (rand() % 150);
      //   spriteCloud1.setPosition({-200, height});
      //   cloud1Active = true;
      // } else {
      //   spriteCloud1.setPosition(
      //       {spriteCloud1.getPosition().x + (cloud1Speed * dt.asSeconds()),
      //        spriteCloud1.getPosition().y});
      //   if (spriteCloud1.getPosition().x > 1920) {
      //     cloud1Active = false;
      //   }
      // }

      std::stringstream ss;
      ss << "Score = " << score;
      scoreText.setString(ss.str());

      for (int i = 0; i < NUM_BRANCHES; i++) {
        float height = i * 150;
        if (branchPositions[i] == side::LEFT) {
          branches[i]->setPosition({610, height});
          branches[i]->setRotation(degrees(180));

        } else if (branchPositions[i] == side::RIGHT) {
          branches[i]->setPosition({1330, height});
          branches[i]->setRotation(degrees(0));

        } else {
          branches[i]->setPosition({3000, height});
        }
      }

      if (logActive) {
        spriteLog.setPosition(
            {spriteLog.getPosition().x + (logSpeedX * dt.asSeconds()),
             spriteLog.getPosition().y + (logSpeedY + dt.asSeconds())});

        if (spriteLog.getPosition().x < -100 ||
            spriteLog.getPosition().x > 2000) {
          logActive = false;
          spriteLog.setPosition({810, 720});
        }
      }
      // has the player been squished by a branch?
      if (branchPositions[5] == playerSide) {
        // death
        paused = true;
        acceptInput = false;

        // draw the gravestone
        spriteRIP.setPosition({525, 760});

        spritePlayer.setPosition({2000, 660});
        messageText.setString("SQUISHED!!");
        FloatRect textRect = messageText.getLocalBounds();
        messageText.setOrigin({textRect.position.x + textRect.size.x / 2.0f,
                               textRect.position.y + textRect.size.y / 2.0f});

        // Play th death sound
        death.play();
      }
    }

    window.draw(spriteBackground);

    for (int i = 0; i < NUM_CLOUDS; i++) {
      window.draw(*clouds[i]);
    }

    for (int i = 0; i < NUM_BRANCHES; i++) {
      window.draw(*branches[i]);
    }

    window.draw(spriteTree);
    window.draw(spritePlayer);

    window.draw(spriteAxe);
    window.draw(spriteLog);
    window.draw(spriteRIP);

    window.draw(spriteBee);
    window.draw(scoreText);

    window.draw(timeBar);
    if (paused) {
      window.draw(messageText);
    }
    window.display();
  }
  return 0;
}

void updateBranches(int seed) {
  for (int j = NUM_BRANCHES - 1; j > 0; j--) {
    branchPositions[j] = branchPositions[j - 1];
  }

  srand((int)time(0) + seed);
  int r = (rand() % 5);
  switch (r) {
    case 0:
      branchPositions[0] = side::LEFT;
      break;
    case 1:
      branchPositions[0] = side::RIGHT;
      break;
    default:
      branchPositions[0] = side::NONE;
      break;
  }
}
