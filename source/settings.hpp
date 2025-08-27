#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>

std::string default_settings[] = {
    "109", // Resolution X
    "101"  // Resolution Y
};

static void load_settings() {
    std::ifstream config_file("config.txt");
    if (config_file.is_open()) {
        std::string line;     
        while (std::getline(config_file, line)) {
            line.erase(std::remove_if(line.begin(), line.end(), isspace), line.end());
            if (line[0] == '#' || line.empty()) continue;

            std::string key;
    
            auto delimiterPos = line.find("=");
            auto name = line.substr(0, delimiterPos);
            auto value = line.substr(delimiterPos + 1);
            std::cout << "Read setting: " << name << " = " << value << std::endl;
            
            if (name == "resolutionX") {
                default_settings[0] = value;
                std::cout << "Updated resolutionX to: " << value << std::endl;
            }
            if (name == "resolutionY") {
                default_settings[1] = value;
                std::cout << "Updated resolutionY to: " << value << std::endl;
            }
        }
    }
    else {
        std::cerr << "Could not find config file, creating one!\n";
        std::ofstream file;

        file.open("config.txt");

        if (!file.is_open()) {
            std::cerr << "[ERROR] Could not create config file" << '\n';
        }

        file.close();
    }
}

static void save_settings() {

}