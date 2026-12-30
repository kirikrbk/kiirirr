#include "config/config.hpp"
#include "memory/reader.hpp"
#include "stands/stands.hpp"
#include "esp/overlay.hpp"
#include "aim/aimbot.hpp"
#include <windows.h>
#include <iostream>

static Overlay g_overlay;
static Stands g_stands;
static Aimbot g_aim;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    Config cfg = load_config("config/default.json");
    Reader reader;

    std::cout << "Ожидание BlueStacks 5 и Standoff 2..." << std::endl;
    while (!reader.connect(cfg.adb_port)) {
        std::cout << "Игра не найдена. Повтор через 2 с..." << std::endl;
        Sleep(2000);
    }
    std::cout << "Подключено." << std::endl;
    g_overlay.init();

    while (true) {
        bool in_match = reader.in_match();
        if (in_match && (GetAsyncKeyState(VK_RSHIFT) & 1))
            g_overlay.toggle_visible();
        g_overlay.render(reader, cfg, in_match);
        g_stands.apply(reader, {cfg.static_distances, cfg.static_respawn_s,
            cfg.dynamic_speed_min, cfg.dynamic_speed_max, cfg.dynamic_respawn_s,
            cfg.frag_limit, cfg.time_limit_min}, true, true);
        g_aim.tick(reader, cfg, in_match);
        Sleep(1000 / cfg.poll_hz);
    }
    return 0;
}
