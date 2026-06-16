#include <Geode/Geode.hpp>

#define SECONDARY_SEED GEODE_WINDOWS(0x6c2ef8) GEODE_ANDROID64(0x1242da0) GEODE_ANDROID32(0xad68b8) GEODE_ARM_MAC(0x8b62b8) GEODE_INTEL_MAC(0x99f028) GEODE_IOS(0x86c9d8)
#define TERTIARY_SEED GEODE_WINDOWS(0x6c2ee0) GEODE_ANDROID64(0x1242080) GEODE_ANDROID32(0xad5cb8) GEODE_ARM_MAC(0x8ba040) GEODE_INTEL_MAC(0x9a2ca8) GEODE_IOS(0x86d518)

uint64_t getSecondarySeed() {
    return *reinterpret_cast<uint64_t*>(geode::base::get() + SECONDARY_SEED);
}
uint64_t getTertiarySeed() {
    return *reinterpret_cast<uint64_t*>(geode::base::get() + TERTIARY_SEED);
}

void setSecondarySeed(uint64_t seed) {
    *reinterpret_cast<uint64_t*>(geode::base::get() + SECONDARY_SEED) = seed;
}
void setTertiarySeed(uint64_t seed) {
    *reinterpret_cast<uint64_t*>(geode::base::get() + TERTIARY_SEED) = seed;
}