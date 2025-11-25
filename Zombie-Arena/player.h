#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;
class Player {
 private:
  const float START_SPEED = 200;
  const float START_HEALTH = 100;

  Vector2f m_Position;
  Texture m_Texture;
  Sprite m_Sprite;
  Vector2f m_Resolution;
  // What size is the current arena
  IntRect m_Arena;
  // Wat blg is echo tile of arena
  int m_TileSize;

  bool m_UpPressed;
  bool m_DownPressed;
  bool m_LeftPressed;
  bool m_RightPressed;

  int m_Health;
  int m_MaxHealth;
  //When was the player last hit
  Time m_LastHit;
  float m_Speed;

public:
  Player();
  //准备对象使用
  void spawn(IntRect arena, Vector2f resolution, int tileSize);
  void resetPlayerStatus();
  bool hit(Time timeHit);
  Time getLastHitTime();
  FloatRect getPosition();
  Vector2f getCenter();
  float getRotation();
  Sprite getSprite();
  int getHealth();

  void moveLeft();
  void moveRight();
  void moveUp();
  void moveDown();
  void stopLeft();
  void stopRight();
  void stopUp();
  void stopDown();
  void update(float elapsedTime, Vector2i mousePosition);
  void upgradeSpeed();
  void upgradeHealth();
  void increaseHealthLevel(int amount);
};
