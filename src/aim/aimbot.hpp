#pragma once
#include "../memory/reader.hpp"
#include "../config/config.hpp"
class Aimbot {
public:
    void tick(Reader& r, const Config& cfg, bool active);
private:
    float smooth_ = 0.35f;
};
