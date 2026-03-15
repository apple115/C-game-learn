#pragma once
#include "Update.h"
#include <memory>
#include <vector>
using namespace sf;
using namespace std;
class LevelUpdate : public Update {
 private:
  bool m_IsPaused = true;
  vector<FloatRect* > m_PlatformPositions;
  float* m_CameraTime = new float;
  FloatRect* m_PlayerPosition;
  float m_PlatfrormCreationInterval = 0;
  float m_TimeSinceLastPlatform = 0;
  int m_NextPlatformToMove = 0;
  int m_NumberOfPlatforms = 0;
  int m_MoveRelativeToPlatform = 0;
  bool m_GameOver = true;
  void positionLevelAtStart();

 public:
  void addPlatformPosition(FloatRect* newPosition);
  void connectToCameraTime(float* cameraTime);
  bool *getIsPausedPointer();
  int getRandomNumber(int minHeight, int maxHeight);

  void update(float fps) override;
  void assemble(shared_ptr<LevelUpdate> levelUpdate,
                shared_ptr<PlayerUpdate> playerUpdate) override;
};
