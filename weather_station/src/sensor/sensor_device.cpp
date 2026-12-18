// Copyright 2025 Haute école d'ingénierie et d'architecture de Fribourg
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

/****************************************************************************
 * @file sensor_device.cpp
 * @author Serge Ayer <serge.ayer@hefr.ch>
 *
 * @brief SensorDevice implementation
 *
 * @date 2025-07-01
 * @version 1.0.0
 ***************************************************************************/

#include "sensor_device.hpp"

// zephyr
#include <zephyr/drivers/sensor.h>

// zpp_lib
#include "zpp_include/time.hpp"
#include "zpp_include/zephyr_error_code.hpp"
#include "zpp_include/zpp_log.hpp"

ZPP_LOG_MODULE_DECLARE(weather_station, CONFIG_APP_LOG_LEVEL);

namespace weather_station {

// When compiled with CONFIG_HTS211, these methods needs access to non-static members
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
zpp_lib::ZephyrResult SensorDevice::initialize() {
  zpp_lib::ZephyrResult res;
#if CONFIG_HTS221
  _sensor_device = DEVICE_DT_GET_ANY(st_hts221);
  if (!device_is_ready(_sensor_device)) {
    ZPP_LOG_ERR("Device %s not found", _sensor_device->name);
    res.assign_error(zpp_lib::ZephyrErrorCode::Nodev);
    return res;
  }
#endif  // CONFIG_HTS221

  return res;
}

// When compiled with CONFIG_HTS211, these methods needs access to non-static members
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
zpp_lib::ZephyrResult SensorDevice::read_temperature(float& temperature) {
  zpp_lib::ZephyrResult res;
#if CONFIG_HTS221
  auto ret = sensor_sample_fetch(_sensor_device);
  if (ret < 0) {
    ZPP_LOG_ERR("Failed to fetch sensor data: %d", ret);
    res.assign_error(zpp_lib::zephyr_to_zpp_error_code(ret));
    return res;
  }

  struct sensor_value temperature_sv = {};
  sensor_channel_get(_sensor_device, SENSOR_CHAN_AMBIENT_TEMP, &temperature_sv);

  temperature = sensor_value_to_float(&temperature_sv);
#else   // CONFIG_HTS221
  static constexpr float kDefaultTemperature = 20.0F;
  temperature                                = kDefaultTemperature;
#endif  // CONFIG_HTS221

  return res;
}

// When compiled with CONFIG_HTS211, these methods needs access to non-static members
// NOLINTNEXTLINE(readability-convert-member-functions-to-static)
zpp_lib::ZephyrResult SensorDevice::read_humidity(float& humidity) {
  zpp_lib::ZephyrResult res;
#if CONFIG_HTS221
  auto ret = sensor_sample_fetch(_sensor_device);
  if (ret < 0) {
    ZPP_LOG_ERR("Failed to fetch sensor data: %d", ret);
    res.assign_error(zpp_lib::zephyr_to_zpp_error_code(ret));
    return res;
  }

  struct sensor_value humidity_sv = {};
  sensor_channel_get(_sensor_device, SENSOR_CHAN_HUMIDITY, &humidity_sv);

  humidity = sensor_value_to_float(&humidity_sv);
#else
  static constexpr float kDefaultHumidity = 50.0F;
  humidity                                = kDefaultHumidity;
#endif  // CONFIG_HTS221

  return res;
}

}  // namespace weather_station
