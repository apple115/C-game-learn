#include "ZombieArena.h"

int createBackground(VertexArray& rVA, IntRect arena) {
  const int TILE_SIZE = 50;
  const int TILE_TYPES = 3;

  const int VERTS_IN_TRIANGLES_FORMING_QUAD = 6;

  int worldWidth = arena.size.x / TILE_SIZE;
  int worldHieght = arena.size.y / TILE_SIZE;

  rVA.setPrimitiveType(sf::PrimitiveType::Triangles);

  rVA.resize(worldWidth * worldHieght * VERTS_IN_TRIANGLES_FORMING_QUAD);
  int currentVertex = 0;

  for (int w = 0; w < worldWidth; w++) {
    for (int h = 0; h < worldHieght; h++) {
      rVA[currentVertex + 0].position = Vector2f(w * TILE_SIZE, h * TILE_SIZE);
      rVA[currentVertex + 1].position =
          Vector2f(w * TILE_SIZE + TILE_SIZE, h * TILE_SIZE);
      rVA[currentVertex + 2].position =
          Vector2f(w * TILE_SIZE + TILE_SIZE, h * TILE_SIZE + TILE_SIZE);
      rVA[currentVertex + 3].position =
          Vector2f(w * TILE_SIZE + TILE_SIZE, h * TILE_SIZE + TILE_SIZE);
      rVA[currentVertex + 4].position = Vector2f(w * TILE_SIZE, h * TILE_SIZE);
      rVA[currentVertex + 5].position =
          Vector2f(w * TILE_SIZE, h * TILE_SIZE + TILE_SIZE);

      if (h == 0 || h == worldHieght - 1 || w == 0 || w == worldWidth - 1) {
        rVA[currentVertex + 0].texCoords =
            Vector2f(0, 0 + TILE_TYPES * TILE_SIZE);
        rVA[currentVertex + 1].texCoords =
            Vector2f(TILE_SIZE, 0 + TILE_TYPES * TILE_SIZE);
        rVA[currentVertex + 2].texCoords =
            Vector2f(TILE_SIZE, TILE_SIZE + TILE_TYPES * TILE_SIZE);
        rVA[currentVertex + 3].texCoords =
            Vector2f(TILE_SIZE, TILE_SIZE + TILE_TYPES * TILE_SIZE);
        rVA[currentVertex + 4].texCoords =
            Vector2f(TILE_SIZE, 0 + TILE_TYPES * TILE_SIZE);
        rVA[currentVertex + 5].texCoords =
            Vector2f(0, TILE_SIZE + TILE_TYPES * TILE_SIZE);
      } else {
        srand((int)time(0) + h * w - h);
        int mOrG = (rand() % TILE_TYPES);

        int verticalOffset = mOrG * TILE_SIZE;
        rVA[currentVertex + 0].texCoords = Vector2f(0, 0 + verticalOffset);

        rVA[currentVertex + 1].texCoords =
            Vector2f(TILE_SIZE, 0 + verticalOffset);

        rVA[currentVertex + 2].texCoords =
            Vector2f(TILE_SIZE, TILE_SIZE + verticalOffset);

        rVA[currentVertex + 3].texCoords =
            Vector2f(TILE_SIZE, TILE_SIZE + verticalOffset);

        rVA[currentVertex + 4].texCoords =
            Vector2f(TILE_SIZE, 0 + verticalOffset);

        rVA[currentVertex + 5].texCoords =
            Vector2f(0, TILE_SIZE + verticalOffset);
      }

      currentVertex = currentVertex + VERTS_IN_TRIANGLES_FORMING_QUAD;
    }
  }

  return TILE_SIZE;
}
