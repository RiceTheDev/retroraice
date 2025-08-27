#include <filesystem>
#include <iostream>
#include <raylib.h>
#include <vector>

static std::vector<std::filesystem::path> cores;
static std::vector<std::filesystem::path> roms;
static int selected_id = 0;

enum class MenuState {
    menu,
    select_core,
    select_rom
} static current_menu;

static void load_folder(const char* roms_folder, const char* cores_folder) {
    const std::filesystem::path roms_path{roms_folder};
    const std::filesystem::path cores_path{cores_folder};

    for (auto const& dir_entry : std::filesystem::directory_iterator{roms_path}) {
        // add every rom to a vector array
        roms.push_back(dir_entry.path());
    }

    for (auto const& dir_entry : std::filesystem::directory_iterator{cores_folder}) {
        // add every core to a vector array
        cores.push_back(dir_entry.path());
    }
}
static void update_menu() {
}

static void update_select_cores() {
    
}

static void update_select_rom() {
    for (int i = 0; i < roms.size(); i++) {
        DrawText("a", 100, i * 32, 32, selected_id != i ? WHITE : BLUE);
    }
    
    std::cout << selected_id << "\n";
    
    if (IsKeyPressed(KEY_UP) && selected_id != 0) {
        selected_id -= 1;
    }
    
    if (IsKeyPressed(KEY_DOWN) && selected_id != roms.size()) {
        selected_id += 1;
    }
}

static void update_gui() {
    switch (current_menu) {
        case MenuState::menu:
            update_menu();
            break;
        case MenuState::select_core:
            update_select_cores();
            break;
        case MenuState::select_rom:
            update_select_rom();
            break;
    }
}

