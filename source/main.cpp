#include <cstdlib>
#include <dlfcn.h>
#include <iostream>
#include <raylib.h>
#include <string>
#include "gui.hpp"
#include "settings.hpp"

int main() {
    load_settings();
    std::cout << default_settings[0] << "\n";
    const int screenWidth = atoi(default_settings[0].c_str());
    const int screenHeight = atoi(default_settings[1].c_str());
    InitWindow(screenWidth, screenHeight, "raylib + dlopen demo");
    SetTargetFPS(60);

    void* handle = dlopen("./minigb_core.so", RTLD_LAZY);
    if (!handle) {
        std::cerr << "[error] " << dlerror() << std::endl;
        return 1;
    }

    auto core_start  = (void(*)()) dlsym(handle, "core_start");
    auto core_update = (void(*)()) dlsym(handle, "core_update");
    auto core_stop   = (void(*)()) dlsym(handle, "core_stop");
    auto core_load_rom   = (void(*)(const char* filepath)) dlsym(handle, "core_load_rom");

    if (!core_start || !core_update || !core_stop || !core_load_rom) {
        std::cerr << "[error] missing symbol: " << dlerror() << std::endl;
        return 1;
    }
    
    core_start();
    core_load_rom("Tetris.gb");
    load_folder("/home/raice/roms", "/home/raice/cores");

    while (!WindowShouldClose()) { 
        BeginDrawing();
        core_update();
        EndDrawing();
    }

    core_stop();
    CloseWindow();
    dlclose(handle);
}
