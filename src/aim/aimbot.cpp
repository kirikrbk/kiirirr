#include "aimbot.hpp"
#include <cmath>
void Aimbot::tick(Reader& r, const Config& cfg, bool active) {
    if (!active || !r.in_match()) return;
    smooth_ = cfg.aim_smooth;
    auto lp = r.local_player();
    Vec3 me = r.entity_pos(lp);
    auto ents = r.entities();
    uintptr_t best = 0; float best_ang = cfg.aim_fov;
    for (auto e : ents) {
        if (e == lp) continue;
        Vec3 p = r.entity_pos(e);
        float dx = p.x - me.x, dy = p.y - me.y, dz = p.z - me.z;
        float ang = std::atan2(std::sqrt(dx*dx + dz*dz), dy) * 57.2958f;
        if (ang < best_ang) { best_ang = ang; best = e; }
    }
    if (best) {
        Vec3 p = r.entity_pos(best);
        (void)p;
    }
}
