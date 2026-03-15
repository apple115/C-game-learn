#pragma once
#include "SFML/Graphics.hpp"
#include "Component.h"
#include <memory>
#include <vector>

using namespace sf;
using namespace std;
class GameObject{
 private:
  vector<shared_ptr<Component>> m_Components;
 public:
  void addComponent(shared_ptr<m_Component> newComponents);

 void update(float elapsedTime);
 void draw(VertexArray& canvas);
};
