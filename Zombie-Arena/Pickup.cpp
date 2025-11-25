#include "Pickup.h"

#include "TextureHolder.h"

Pickup::Pickup(int type)
    : m_Sprite(TextureHolder::GetTexture("graphics/health_pickup.png")),
      m_Type(type) {
  if (m_Type == 1) {
    m_Sprite = Sprite(TextureHolder::GetTexture("graphics/health_pickup.png"));
    m_Value = HEALTH_START_VALUE;
  } else {
    m_Sprite = Sprite(TextureHolder::GetTexture("graphics/ammo_pickup.png"));
    m_Value = AMMO_START_VALUE;
  }
  m_Sprite.setOrigin({25, 25});
  m_SecondsToLive = START_SECONDS_TO_LIVE;
  m_SecondsToWait = START_WAIT_TIME;
}

void Pickup::setArena(IntRect arena) {
  m_Arena.position.x = arena.position.x + 50;
  m_Arena.size.x = arena.size.x - 50;
  m_Arena.position.y = arena.position.y + 50;
  m_Arena.size.y = arena.size.y;
  spawn();
}

void Pickup::spawn() {
  srand((int)time(0) / m_Type);
  int x = (rand() % m_Arena.size.x);
  srand((int)time(0) * m_Type);
  int y = (rand() % m_Arena.size.y);

  m_SecondsSinceSpawn = 0;
  m_Spawned = true;
  m_Sprite.setPosition({static_cast<float>(x), static_cast<float>(y)});
}

FloatRect Pickup::getPosition() { return m_Sprite.getGlobalBounds(); }

Sprite Pickup::getSprite() { return m_Sprite; }

bool Pickup::isSpawned() { return m_Spawned; }

int Pickup::gotIt() {
  m_Spawned = false;
  m_SecondsSinceDeSpawn = 0;
  return m_Value;
}

void Pickup::update(float elapsedTime) {
  if (m_Spawned) {
    m_SecondsSinceSpawn += elapsedTime;
  } else {
    m_SecondsSinceDeSpawn += elapsedTime;
  }

  if (m_SecondsSinceSpawn > m_SecondsToLive && m_Spawned) {
    m_Spawned = false;
    m_SecondsSinceDeSpawn = 0;
  }

  if (m_SecondsSinceDeSpawn > m_SecondsToWait && !m_Spawned) {
    spawn();
  }
}

void Pickup::upgrade() {
  if (m_Type == 1) {
    m_Value += (HEALTH_START_VALUE * .5);
  } else {
    m_Value += (AMMO_START_VALUE * .5);
  }
  m_SecondsToLive += (START_SECONDS_TO_LIVE / 10.0f);
  m_SecondsToWait -= (START_WAIT_TIME / 10.0f);
}
