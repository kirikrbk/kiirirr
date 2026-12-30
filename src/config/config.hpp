#pragma once
#include <string>
#include <vector>
struct Config {
    std::string toggle_key = "RSHIFT";
    int poll_hz = 60, adb_port = 5555;
    bool esp_skeleton = true, esp_boxes = true, esp_hp = true, esp_distance = true;
    float aim_fov = 3.0f, aim_smooth = 0.35f;
    int aim_trigger_delay_ms = 20;
    std::vector<int> static_distances = {10,20,30,40,50};
    float static_respawn_s = 1.5f;
    float dynamic_speed_min = 2.0f, dynamic_speed_max = 4.0f, dynamic_respawn_s = 0.8f;
    int frag_limit = 50, time_limit_min = 10;
};
Config load_config(const std::string& path);
