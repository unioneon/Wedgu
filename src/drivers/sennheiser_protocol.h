#pragma once
#include <algorithm>
#include <vector>
#include <cstdint>

// Independently encoded from the published GSP 670 / GSA 70 protocol research:
// https://github.com/mrcanofcatfood/gsp670-linux/blob/main/docs/verified-secom-opcodes.md
// Experimental: that project's tested firmware ACKs battery requests without a value.
namespace sennheiser {
using Bytes = std::vector<uint8_t>;
inline uint8_t Crc(const uint8_t* data, size_t count) {
    uint8_t crc = 0xFF;
    for (size_t i = 0; i < count; ++i) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; ++bit) crc = (crc & 0x80) ? (crc << 1) ^ 7 : crc << 1;
    }
    return crc;
}
inline Bytes BatteryRequest() {
    Bytes q(107, 0);
    const uint8_t header[] = {1, 0xEB, 0xFE, 1, 0, 4, 0, 0x0E, 0, 4, 0};
    std::copy(std::begin(header), std::end(header), q.begin());
    q[13] = 0x12; q[15] = 3;
    q[11] = Crc(q.data() + 13, 4);
    return q;
}
inline int BatteryReply(const Bytes& r) {
    // Accept only a data reply, never an ACK, echo, unrelated event or malformed frame.
    if (r.size() != 107 || r[0] != 1 || r[1] != 0xEB || r[2] != 0xFE || r[3] != 1 || r[4] != 0 ||
        r[5] != 4 || r[6] != 0 || r[7] != 0 || r[8] != 0 || r[9] != 6 || r[10] != 0 || r[12] != 0)
        return -1;
    if (Crc(r.data() + 13, 6) != r[11] || r[13] != 0x12 || r[14] || r[15] != 3 || r[16] || r[18]) return -1;
    return r[17] <= 100 ? r[17] : -1;
}
}
