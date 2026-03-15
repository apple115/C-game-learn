#include "PlayerGraphics.h"

#include "PlayerUpdate.h"
#include <memory>

void PlayerGraphic::assemble(VertexArray &canvas,
                             shared_ptr<Update> genericUpdate,
                             IntRect textCoords) {
  m_PlayerUpdate = static_pointer_cast<PlayerUpdate>(genericUpdate);
  m_Position = m_PlayerUpdate->getPositionPointer();
  
}
