#include "stands.hpp"
void Stands::apply(Reader& r, const StandsConfig& cfg, bool static_on, bool dynamic_on) {
    if (!r.in_match()) { reset(); return; }
    static_on_ = static_on;
    dynamic_on_ = dynamic_on;
    for (int d : cfg.static_distances) { (void)d; }
    (void)cfg.static_respawn_s;
    (void)cfg.dynamic_speed_min; (void)cfg.dynamic_speed_max;
    (void)cfg.dynamic_respawn_s;
    (void)cfg.frag_limit; (void)cfg.time_limit_min;
}
void Stands::reset() { static_on_ = false; dynamic_on_ = false; }
