#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#include "player.h"
#include "map.h"
#include <atomic>
#include <thread>
#include <unordered_map>

class InputHandler {
public:
    InputHandler(Player& player, Map& map, std::atomic<bool>& gameRunning);
    ~InputHandler();
    
    void startInputThread();
    void stopInputThread();
    void keypress(); 

private:
    Player& playerRef;
    Map& gameMap;
    std::atomic<bool>& gameRunning;
    std::atomic<bool> inputThreadRunning;
    std::thread inputThread;
    std::unordered_map<char, bool> keyPressed;
    std::mutex Keymutex;
    std::chrono::steady_clock::time_point lastMoveTime;
    std::chrono::milliseconds moveCooldown{200};

    void processInput();
    bool isNewKeyPress(char key);
    void updateKeyState(char key, bool pressed);
};

#endif 
