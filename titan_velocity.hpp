#pragma once

#include <cmath>
#include <cstdint>
#include <limits>

namespace studica_driver::titan_protocol {

// Firmware SET_TARGET_VELOCITY uses signed hundredths of RPM. Perform scaling
// and rounding in double: float multiplication near INT32_MAX can round upward
// to 2147483648, making an otherwise guarded integer cast undefined.
inline bool encode_velocity_rpm(float rpm, int32_t &encoded) {
  if (!std::isfinite(rpm))
    return false;
  const double rounded = std::round(static_cast<double>(rpm) * 100.0);
  if (rounded < std::numeric_limits<int32_t>::min() ||
      rounded > std::numeric_limits<int32_t>::max())
    return false;
  encoded = static_cast<int32_t>(rounded);
  return true;
}

}  // namespace studica_driver::titan_protocol
