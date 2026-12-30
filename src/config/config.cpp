#include "config.hpp"
#include <fstream>
#include <nlohmann/json.hpp>
Config load_config(const std::string& path) {
    Config c;
    std::ifstream f(path);
    if (!f) return c;
    auto j = nlohmann::json::parse(f);
    c.toggle_key = j.value("toggle_key", c.toggle_key);
    c.poll_hz = j.value("poll_hz", c.poll_hz);
    c.adb_port = j.value("adb_port", c.adb_port);
    auto& e = j["esp"];
    c.esp_skeleton = e.value("skeleton", true);
    c.esp_boxes = e.value("boxes", true);
    c.esp_hp = e.value("hp", true);
    c.esp_distance = e.value("distance", true);
    auto& a = j["aimbot"];
    c.aim_fov = a.value("fov", 3.0f);
    c.aim_smooth = a.value("smooth", 0.35f);
    c.aim_trigger_delay_ms = a.value("trigger_delay_ms", 20);
    auto& s = j["stands"];
    c.static_distances = s["static"]["distances"].get<std::vector<int>>();
    c.static_respawn_s = s["static"].value("respawn_s", 1.5f);
    c.dynamic_speed_min = s["dynamic"]["speed_ms"][0].get<float>();
    c.dynamic_speed_max = s["dynamic"]["speed_ms"][1].get<float>();
    c.dynamic_respawn_s = s["dynamic"].value("respawn_s", 0.8f);
    c.frag_limit = s.value("frag_limit", 50);
    c.time_limit_min = s.value("time_limit_min", 10);
    return c;
}
