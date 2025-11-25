#include "TextureHolder.h"

#include <assert.h>

#include <iostream>

TextureHolder* TextureHolder::m_s_Instance = nullptr;
TextureHolder::TextureHolder() {
  assert(m_s_Instance == nullptr);
  m_s_Instance = this;
}

Texture& TextureHolder::GetTexture(string const& filename) {
  auto& m = m_s_Instance->m_textures;

  auto keyValuePair = m.find(filename);

  if (keyValuePair != m.end()) {
    return keyValuePair->second;
  } else {
    auto& texture = m[filename];
    if (!texture.loadFromFile(filename)) {
      std::cout << "没有加载到";
    }
    return texture;
  }
}
