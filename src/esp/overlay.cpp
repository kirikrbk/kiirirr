#include "overlay.hpp"
#include <windows.h>
static bool g_visible = false;
bool Overlay::init() { return true; }
void Overlay::toggle_visible() { g_visible = !g_visible; }
void Overlay::set_visible(bool v) { g_visible = v; }
bool Overlay::visible() const { return g_visible; }

void Overlay::render(Reader& r, const Config& cfg, bool in_match) {
    if (!in_match || !g_visible) return;
    auto ents = r.entities();
    for (auto e : ents) {
        Vec3 p = r.entity_pos(e);
        int hp = r.entity_hp(e);
        (void)p; (void)hp;
        if (cfg.esp_boxes) { }
        if (cfg.esp_skeleton) { }
        if (cfg.esp_hp) { }
        if (cfg.esp_distance) { }
    }
}
