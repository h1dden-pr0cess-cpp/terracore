
#ifndef TERRACORE_CORE_UNITS_HPP
#define TERRACORE_CORE_UNITS_HPP

#include "terracore/core/types.hpp"

namespace terracore::core {

struct Celsius {
    f32 value{};
};

struct RelativeHumidity {
    f32 percent{};
};

struct CarbonDioxide {
    u16 ppm{};
};

struct Illuminance {
    f32 lux{};
};

struct Pressure {
    f32 pascal{};
};

} // namespace terracore::core

#endif // TERRACORE_CORE_UNITS_HPP

