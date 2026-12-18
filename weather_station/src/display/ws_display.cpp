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
 * @file ws_display.cpp
 * @author Serge Ayer <serge.ayer@hefr.ch>
 *
 * @brief Weather Station Display header file
 *
 * @date 2026-06-01
 * @version 1.0.0
 ***************************************************************************/

#include "ws_display.hpp"

// zephyr

// std
#include <cstdio>
#include <format>
#include <string>

// zpp_lib
#include "zpp_include/display.hpp"
#include "zpp_include/zpp_log.hpp"

// icons and fonts
#include "fonts.hpp"
#include "humidity_icon_50.hpp"
#include "thermometer_icon_50.hpp"

ZPP_LOG_MODULE_DECLARE(weather_station, CONFIG_APP_LOG_LEVEL);

namespace weather_station {

#if CONFIG_DISPLAY == 1

// create the Display instance as a global variable (not on stack)
// static zpp_lib::Display gDisplay;

// constants
static constexpr uint32_t kTitleHeight = 60;

// type definitions for icons
struct ImageInfo {
  const uint32_t* p_image_data;
  uint8_t image_width;
  uint8_t image_height;
};

static constexpr uint8_t kNbrOfIcons = 2;
// NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays, modernize-avoid-c-arrays) -- static data known at compile time
static constexpr ImageInfo kImageInfo[kNbrOfIcons] = {
    {.p_image_data = kThermometerIcon,       // NOLINT(cppcoreguidelines-pro-bounds-array-to-pointer-decay)
     .image_width  = kThermometerIconWidth,  // static data known at compile time
     .image_height = kThermometerIconHeight},
    {.p_image_data = kHumidityIcon,       // NOLINT(cppcoreguidelines-pro-bounds-array-to-pointer-decay)
     .image_width  = kHumidityIconWidth,  // static data known at compile time
     .image_height = kHumidityIconHeight}};

zpp_lib::ZephyrResult WSDisplay::initialize(zpp_lib::Display::Color color) {
  // initialize the display
  auto res = _display.initialize();
  if (!res) {
    ZPP_LOG_ERR("Failed to initialized display: %d", static_cast<int>(res.error()));
    return res;
  }
  ZPP_LOG_DBG("Display initialized");

  // register color to use
  _color = color;

  // setup background
  _display.fill_display(zpp_lib::Display::Color::White);

  // compute positions
  compute_positions();

  // display title
  display_title();

  // display icons (with lines)
  display_icons();

  return res;
}

void WSDisplay::compute_positions() {
  // horizontal and vertical lines below title bar
  _vert_line_xpos  = _display.get_width() / 2;
  _info_box_height = (_display.get_height() - kTitleHeight);
  _hor_line_ypos   = kTitleHeight + (_info_box_height / 2);
  // temperature (top right)
  _temperature_icon_xpos       = _vert_line_xpos + kIconXMargin;
  _temperature_icon_ypos       = _hor_line_ypos - (_info_box_height / 4) - (kImageInfo[kTemperatureIndex].image_height / 2);
  uint32_t temp_text_box_width = _display.get_width() - _temperature_icon_xpos;
  _temperature_text_mid_xpos   = _temperature_icon_xpos + (temp_text_box_width / 2) + kTextXMargin;
  _temperature_text_ypos       = _hor_line_ypos - (_info_box_height / 4);
  // humidity (bottom right)
  _humidity_icon_xpos              = _vert_line_xpos + kIconXMargin;
  _humidity_icon_ypos              = _hor_line_ypos + (_info_box_height / 4) - (kImageInfo[kHumidityIndex].image_height / 2);
  uint32_t humidity_text_box_width = _display.get_width() - _humidity_icon_xpos;
  _humidity_text_mid_xpos          = _humidity_icon_xpos + (humidity_text_box_width / 2) + kTextXMargin;
  _humidity_text_ypos              = _hor_line_ypos + (_info_box_height / 4);
}

void WSDisplay::display_title() {
  _display.fill_rectangle(_color, 0, 0, _display.get_width(), kTitleHeight);
  _display.set_background_color(_color);
  _display.set_font(get_font18());
  _display.draw_string_at_line(zpp_lib::Display::Color::White, 1, "Weather Station", zpp_lib::Display::AlignMode::Center);
  _display.set_background_color(zpp_lib::Display::Color::White);
}

void WSDisplay::display_icons() {
  // draw the vertical and horizontal lines
  _display.draw_vertical_line(_color, _vert_line_xpos, kTitleHeight, _display.get_height() - kTitleHeight, kLineThickness);
  _display.draw_horizontal_line(_color, 0, _hor_line_ypos, _display.get_width(), kLineThickness);

  // draw the temperature icon
  _display.draw_icon(_temperature_icon_xpos,
                     _temperature_icon_ypos,
                     kImageInfo[kTemperatureIndex].p_image_data,
                     kImageInfo[kTemperatureIndex].image_width,
                     kImageInfo[kTemperatureIndex].image_height);
  // draw the humidity icon
  _display.draw_icon(_humidity_icon_xpos,
                     _humidity_icon_ypos,
                     kImageInfo[kHumidityIndex].p_image_data,
                     kImageInfo[kHumidityIndex].image_width,
                     kImageInfo[kHumidityIndex].image_height);
}

inline std::string print_msg(double value, const char* format) {
  // std::format produces a link error when compiled for qemu_x86, so we use snprintf instead
  constexpr uint32_t kMaxGearStrLength = 10;  // max string length is 10 characters
  // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays)
  char buf[kMaxGearStrLength] = {};
  // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-array-to-pointer-decay)
  snprintf(buf, sizeof(buf), format, value);
  // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-array-to-pointer-decay)
  return {buf};
}

void WSDisplay::display_temperature(float temperature) {
  _display.set_font(get_font16());
  std::string str    = print_msg(static_cast<double>(temperature), "{%.1f}\260C");
  uint32_t str_width = _display.get_string_width(str);
  uint32_t text_xpos = _temperature_text_mid_xpos - (str_width / 2);
  uint32_t text_ypos = _temperature_text_ypos - (_display.get_font()->height / 2);
  _display.draw_string_at(_color, text_xpos, text_ypos, str);
}

void WSDisplay::display_humidity(float humidity) {
  _display.set_font(get_font16());
  std::string str    = print_msg(static_cast<double>(humidity), "{%.1f}%%");
  uint32_t str_width = _display.get_string_width(str);
  uint32_t text_xpos = _humidity_text_mid_xpos - (str_width / 2);
  uint32_t text_ypos = _humidity_text_ypos - (_display.get_font()->height / 2);
  _display.draw_string_at(_color, text_xpos, text_ypos, str);
}

#endif  // CONFIG_DISPLAY

}  // namespace weather_station
