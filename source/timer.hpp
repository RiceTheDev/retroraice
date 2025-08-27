#include <chrono>
#include <thread>

template<int FPS>
class timer {
public:
    timer() {
        frameDuration = std::chrono::duration<double>(1.0 / FPS);
        lastFrame = std::chrono::high_resolution_clock::now();
    }
    
    void sleep() {
        auto now = std::chrono::high_resolution_clock::now();
        auto elapsed = now - lastFrame;
        if (elapsed < frameDuration) {
            std::this_thread::sleep_for(frameDuration - elapsed);
        }
        lastFrame = std::chrono::high_resolution_clock::now();
    }
private:
    std::chrono::time_point<std::chrono::high_resolution_clock> lastFrame;
    std::chrono::duration<double> frameDuration;
};