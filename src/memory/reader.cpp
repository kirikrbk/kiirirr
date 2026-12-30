#include "reader.hpp"
#include "offsets.hpp"
#include <cstring>
#include <cstdio>
#include <string>

static std::string adb_shell(int port, const std::string& cmd) {
    std::string full = "adb -s 127.0.0.1:" + std::to_string(port) + " shell " + cmd;
    FILE* p = popen(full.c_str(), "r");
    if (!p) return {};
    char buf[4096]; std::string out;
    while (fgets(buf, sizeof(buf), p)) out += buf;
    pclose(p);
    return out;
}

bool Reader::connect(int adb_port) {
    port_ = adb_port;
    auto out = adb_shell(port_, "pidof com.axlebolt.standoff2");
    if (out.empty()) return false;
    pid_ = std::stoi(out);
    return true;
}

bool Reader::read(uintptr_t addr, void* buf, size_t size) {
    std::string cmd = "dd if=/proc/" + std::to_string(pid_) +
                      "/mem bs=1 skip=" + std::to_string(addr) +
                      " count=" + std::to_string(size) + " 2>/dev/null";
    auto out = adb_shell(port_, cmd);
    if (out.size() < size) return false;
    std::memcpy(buf, out.data(), size);
    return true;
}

bool Reader::in_match() {
    uint8_t v = 0;
    if (!read(offsets::in_match_off, &v, 1)) return false;
    return v != 0;
}

Vec3 Reader::entity_pos(uintptr_t ent) {
    Vec3 v{};
    read(ent + offsets::pos_off, &v, sizeof(v));
    return v;
}

int Reader::entity_hp(uintptr_t ent) {
    int hp = 0;
    read(ent + offsets::hp_off, &hp, sizeof(hp));
    return hp;
}

std::string Reader::entity_name(uintptr_t ent) {
    char name[32]{};
    read(ent + offsets::name_off, name, sizeof(name) - 1);
    return std::string(name);
}

std::vector<uintptr_t> Reader::entities() {
    std::vector<uintptr_t> list;
    uintptr_t base = 0;
    read(offsets::entity_list, &base, sizeof(base));
    for (uintptr_t i = 0; i < 64; ++i) {
        uintptr_t ent = 0;
        if (read(base + i * sizeof(uintptr_t), &ent, sizeof(ent)) && ent)
            list.push_back(ent);
    }
    return list;
}

uintptr_t Reader::local_player() {
    uintptr_t lp = 0;
    read(offsets::local_player, &lp, sizeof(lp));
    return lp;
}
