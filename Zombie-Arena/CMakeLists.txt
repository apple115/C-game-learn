cmake_minimum_required(VERSION 3.28)
project(Zombie-Arena)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 查找 SFML 库（Homebrew 安装的通常会自动找到）
# COMPONENTS 指定需要的模块：system, window, graphics, audio, network
find_package(SFML 3.0 COMPONENTS System Window Graphics Audio REQUIRED)

# 添加可执行文件
# 如果你的源文件有多个，可以这样添加：
# add_executable(${PROJECT_NAME} main.cpp game.cpp player.cpp)
add_executable(${PROJECT_NAME} player.cpp player.h ZombieArena.cpp ZombieArena.h CreateBackground.cpp CreateHorde.cpp Zombie.h Zombie.cpp  TextureHolder.cpp  TextureHolder.h Bullet.cpp Bullet.h Pickup.cpp Pickup.h)

# 链接 SFML 库到可执行文件
target_link_libraries(${PROJECT_NAME}
    SFML::System      # 核心系统功能（时钟、线程等）
    SFML::Window      # 窗口管理
    SFML::Graphics    # 图形渲染（精灵、文本、形状等）
    SFML::Audio       # 音频播放
    # SFML::Network    # 网络功能（如果需要的话取消注释）
)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
