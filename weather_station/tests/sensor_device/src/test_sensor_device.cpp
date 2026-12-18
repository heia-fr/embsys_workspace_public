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
 * @file test_sensor_device.cpp
 * @author Serge Ayer <serge.ayer@hefr.ch>
 *
 * @brief Test program for the SensorDevice class
 *
 * @date 2025-07-01
 * @version 1.0.0
 ***************************************************************************/

// zephyr
#include <zephyr/ztest.h>

// weather station
#include "sensor/sensor_device.hpp"

// zpp_lib
#include "zpp_include/this_thread.hpp"
#include "zpp_include/zpp_log.hpp"
#include "zpp_include/zpp_test.hpp"

ZPP_LOG_MODULE_REGISTER(weather_station, CONFIG_APP_LOG_LEVEL);

ZPP_ZTEST(sensor_device, test_sensor_device) {
  // create the SensorDevice instance
  weather_station::SensorDevice sensor_device;

  // TODO(students): implement the test case for the SensorDevice class
}

ZPP_ZTEST_SUITE(sensor_device, nullptr, nullptr, nullptr, nullptr, nullptr);
