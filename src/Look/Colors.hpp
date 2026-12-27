// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#pragma once

#include "ui/canvas/Color.hpp"

#ifdef XCSOAR_TESTING
static constexpr Color COLOR_XCSOAR_LIGHT = Color(0xed, 0x90, 0x90);
static constexpr Color COLOR_XCSOAR = Color(0xd0, 0x17, 0x17);
static constexpr Color COLOR_XCSOAR_DARK = Color(0x5d, 0x0a, 0x0a);
#else
static constexpr Color COLOR_XCSOAR_LIGHT = Color(0xc3, 0xce, 0xff);
static constexpr Color COLOR_XCSOAR = Color(0x2f, 0x49, 0xd1);
static constexpr Color COLOR_XCSOAR_DARK = Color(0x14, 0x1f, 0x7a);
#endif

/**
 * Dark mode color palette derived from the XCSoar brand color.
 */
static constexpr Color COLOR_DARK_THEME_BACKGROUND =
  Color(0x0e, 0x11, 0x17);
static constexpr Color COLOR_DARK_THEME_CAPTION =
  Color(0x0e, 0x11, 0x17);
static constexpr Color COLOR_DARK_THEME_CAPTION_INACTIVE =
  Color(0x30, 0x30, 0x30);
static constexpr Color COLOR_DARK_THEME_LIST =
  Color(0x17, 0x1b, 0x24);
static constexpr Color COLOR_DARK_THEME_LIST_SELECTED =
  Color(0x27, 0x2e, 0x3d);
static constexpr Color COLOR_DARK_THEME_BUTTON =
  Color(0x23, 0x29, 0x37);
static constexpr Color COLOR_DARK_THEME_GRADIENT_TOP =
  Color(0x0e, 0x11, 0x17);

/**
 * Light mode dialog background colors (cool neutral).
 */
static constexpr Color COLOR_DIALOG_BACKGROUND =
  Color(0xee, 0xf0, 0xf5);
static constexpr Color COLOR_DIALOG_GRADIENT_TOP =
  Color(0xee, 0xf0, 0xf5);

/**
 * Flat card design: InfoBox cards, the gap around them, their
 * captions and the fill of an idle button.
 */
static constexpr Color COLOR_CARD_GAP = Color(0xd5, 0xd9, 0xe3);
static constexpr Color COLOR_CARD_CAPTION = Color(0x55, 0x5e, 0x72);
static constexpr Color COLOR_CARD_GAP_DARK = Color(0x05, 0x07, 0x0a);
static constexpr Color COLOR_CARD_DARK = Color(0x17, 0x1b, 0x24);
static constexpr Color COLOR_CARD_CAPTION_DARK = Color(0x93, 0x9d, 0xb3);
static constexpr Color COLOR_FLAT_BUTTON = Color(0xdc, 0xe0, 0xeb);

/**
 * Admonition colors for Markdown rendering.
 */
static constexpr Color COLOR_ADMONITION_IMPORTANT =
  Color(0xd0, 0x6b, 0x00);
static constexpr Color COLOR_ADMONITION_IMPORTANT_DARK =
  Color(0xff, 0xa0, 0x30);
static constexpr Color COLOR_ADMONITION_TIP =
  Color(0x00, 0x80, 0x00);

/**
 * A muted green readable on light backgrounds.
 * Standard COLOR_GREEN (0,255,0) is too bright on white.
 */
static constexpr Color COLOR_LIGHT_GREEN = Color(0x00, 0xc0, 0x00);

/**
 * A dark amber readable on light backgrounds.
 * Standard COLOR_YELLOW (255,255,0) is invisible on white.
 */
static constexpr Color COLOR_AMBER = Color(0xb3, 0x5a, 0x00);

/**
 * Airspace warning list / map-item status badge colours.
 */
static constexpr Color COLOR_AIRSPACE_WARNING_INSIDE =
  Color(254, 50, 50);
static constexpr Color COLOR_AIRSPACE_WARNING_NEAR =
  Color(254, 254, 50);
static constexpr Color COLOR_AIRSPACE_WARNING_INSIDE_ACK =
  Color(254, 100, 100);
static constexpr Color COLOR_AIRSPACE_WARNING_NEAR_ACK =
  Color(254, 254, 100);

/**
 * Badge fill for a clearance status.  Saturated so it sits with the
 * red Inside and yellow Near badges.  The caption is black.  The
 * row name stays dim; see COLOR_CLEARANCE.
 */
static constexpr Color COLOR_AIRSPACE_CLEARED = Color(0x00, 0xc8, 0x00);

/**
 * Dim green for a cleared airspace name, analogous to COLOR_GRAY
 * for a day-acknowledged row.
 */
static constexpr Color COLOR_CLEARANCE = Color(0x00, 0x80, 0x00);

/**
 * Text colour for an airspace that has clearance.
 *
 * The name is dimmed so a cleared row reads as quieter than an
 * active warning.  On a light list, keep white when the list has
 * already chosen it for the cursor: this green disappears on that
 * blue bar.
 */
[[nodiscard]]
constexpr Color
AirspaceClearanceTextColor(bool dark_mode, Color row_text) noexcept
{
  if (!dark_mode && row_text == COLOR_WHITE)
    return row_text;
  return COLOR_CLEARANCE;
}

/**
 * XCTherm overlay palette.
 */
static constexpr Color COLOR_XCTHERM_BLUE = Color(0x00, 0x00, 0xc8);
static constexpr Color COLOR_XCTHERM_BRIGHT_CYAN = Color(0x00, 0xd0, 0xff);
static constexpr Color COLOR_XCTHERM_SKY_BLUE = Color(0x60, 0xe0, 0xff);
static constexpr Color COLOR_XCTHERM_LIGHT_BLUE = Color(0xa0, 0xe8, 0xff);
static constexpr Color COLOR_XCTHERM_PALE_BLUE = Color(0xc8, 0xf0, 0xff);
static constexpr Color COLOR_XCTHERM_CREAM = Color(0xf0, 0xf0, 0xc0);
static constexpr Color COLOR_XCTHERM_YELLOW = Color(0xff, 0xff, 0x00);
static constexpr Color COLOR_XCTHERM_GOLD = Color(0xff, 0xd0, 0x00);
static constexpr Color COLOR_XCTHERM_ORANGE = Color(0xff, 0xa0, 0x00);
static constexpr Color COLOR_XCTHERM_RED_ORANGE = Color(0xff, 0x40, 0x00);
static constexpr Color COLOR_XCTHERM_RED = Color(0xff, 0x00, 0x00);
static constexpr Color COLOR_XCTHERM_PURPLE = Color(0xa0, 0x20, 0xf0);

/** Wind arrow: the average wind of an external sensor (map overlay). */
static constexpr Color COLOR_WIND_ARROW_EXTERNAL = Color(0x80, 0x80, 0xff);

/** Wind arrow: the instantaneous wind of an external sensor. */
static constexpr Color COLOR_WIND_ARROW_INSTANTANEOUS =
  Color(0x80, 0xff, 0x80);

static constexpr uint8_t ALPHA_OVERLAY = 0xA0;
