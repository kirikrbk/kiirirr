#pragma once
#include "../memory/reader.hpp"
#include "../config/config.hpp"
class Overlay {
public:
    bool init();
    void render(Reader& r, const Config& cfg, bool in_match);
    void toggle_visible();
    void set_visible(bool v);
    bool visible() const;
private:
    bool visible_ = false;
};
