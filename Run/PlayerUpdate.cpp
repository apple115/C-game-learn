#include "PlayerUpdate.h"

#include <memory>

#include "InputReceiver.h"
#include "LevelUpdate.h"
#include "SoundEngine.h"
FloatRect* PlayerUpdate::getPositionPointer() { return &m_Position; }

bool* PlayerUpdate::getGroundedPointer() { return &m_IsGrounded; }

InputReceiver* PlayerUpdate::getInputReceiver() { return &m_InputReceiver; }

void PlayerUpdate::assemble(shared_ptr<LevelUpdate> levelUpdate,
                            shared_ptr<PlayerUpdate> playerUpdate) {

  SoundEngine::SoundEngine();
  m_Position.size.x = PLAYER_WIDTH;
  m_Position.size.y = PLAYER_HEIGHT;
  m_IsPaused = levelUpdate->getIsPausedPointer();
}

void PlayerUpdate::handleInput() { m_InputReceiver.clearEvents(); }

void PlayerUpdate::update(float timeTakenThisFrame) {
  handleInput();
}
