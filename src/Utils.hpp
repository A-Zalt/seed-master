#include <Geode/Geode.hpp>
#include <Geode/utils/string.hpp>

#define SECONDARY_SEED GEODE_WINDOWS(0x90bff0) GEODE_ANDROID32(0xd2c3f8) GEODE_ANDROID64(0x155d2c0) GEODE_ARM_MAC(0xace4e8) GEODE_INTEL_MAC(0xbe12a0) GEODE_IOS(0x9f5858)
#define TERTIARY_SEED GEODE_WINDOWS(0x90bfd8) GEODE_ANDROID32(0xd2b880) GEODE_ANDROID64(0x155c680) GEODE_ARM_MAC(0xad2f80) GEODE_INTEL_MAC(0xbe5c38) GEODE_IOS(0x9f63d8)

using namespace geode::prelude;
template <geode::utils::string::ConstexprString S, typename T>
T const& getSettingFast() {
    static T value = (
        listenForSettingChanges<T>(S.data(), [](T val) {
            value = std::move(val);
        }),
        getMod()->getSettingValue<T>(S.data())
    );
    return value;
}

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