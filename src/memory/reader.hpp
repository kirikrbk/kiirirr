#pragma once
#include <cstdint>
#include <string>
#include <vector>
struct Vec3 { float x, y, z; };
class Reader {
public:
    bool connect(int adb_port);
    bool read(uintptr_t addr, void* buf, size_t size);
    bool in_match();
    Vec3 entity_pos(uintptr_t ent);
    int entity_hp(uintptr_t ent);
    std::string entity_name(uintptr_t ent);
    std::vector<uintptr_t> entities();
    uintptr_t local_player();
    float view_matrix[16]{};
private:
    int port_ = 0;
    int pid_ = 0;
};
