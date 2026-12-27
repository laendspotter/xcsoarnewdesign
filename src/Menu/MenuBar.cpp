// SPDX-License-Identifier: GPL-2.0-or-later
// Copyright The XCSoar Project

#include "MenuBar.hpp"
#include "ui/window/ContainerWindow.hpp"
#include "ui/window/SingleWindow.hpp"
#include "Input/InputEvents.hpp"
#include "Screen/Layout.hpp"
#include "Asset.hpp"
#include "Hardware/CPU.hpp"

#include <algorithm>
#include <cassert>

static constexpr std::chrono::duration<double> SLIDE_DURATION =
  std::chrono::milliseconds(160);

unsigned
MenuBar::GetButtonHeight(unsigned screen_height, bool portrait) noexcept
{
  unsigned height = std::max(1u,
    screen_height / (portrait ? menubar_height_scale_factor : 5u));
  const unsigned cap = Layout::GetInflightButtonHeight();
  if (portrait && cap > 0 && height > cap)
    height = cap;
  return height;
}

[[gnu::pure]]
static PixelRect
GetButtonPosition(unsigned i, PixelRect rc)
{
  const unsigned screen_width = rc.GetWidth();
  const unsigned screen_height = rc.GetHeight();
  const bool portrait = screen_height > screen_width;

  unsigned width = std::max(1u, screen_width / (portrait ? 4u : 5u));
  unsigned height = MenuBar::GetButtonHeight(screen_height, portrait);

  if (i == 0) {
    rc.left = rc.right;
    rc.top = rc.bottom;
  } else if (i < 5) {
    if (portrait) {
      rc.left += width * (i - 1);
      rc.top = rc.bottom - height;
    } else
      rc.top += height * (i - 1);
  } else {
    if (portrait)
      width = std::max(1u, screen_width / 3);

    rc.left = rc.right - width;
    rc.top += (i - 5) * height;
  }

  rc.right = rc.left + width;
  rc.bottom = rc.top + height;
  return rc;
}

bool
MenuBar::Button::OnClicked() noexcept
{
  if (event > 0)
    InputEvents::ProcessEvent(event);
  return true;
}

MenuBar::MenuBar(ContainerWindow &parent, const PixelRect &rc,
                 const ButtonLook &_look)
  :look(_look), area(rc)
{
  WindowStyle style;
  style.Hide();
  style.Border();

  for (unsigned i = 0; i < MAX_BUTTONS; ++i) {
    targets[i] = GetButtonPosition(i, rc);
    buttons[i].Create(parent, look, "", targets[i], style);
  }
}

void
MenuBar::ShowButton(unsigned i, bool enabled, const char *text,
                    unsigned event)
{
  assert(i < MAX_BUTTONS);

  Button &button = buttons[i];

  button.SetMenuCaption(look, text);
  button.SetEnabled(enabled && event > 0);
  button.SetEvent(event);

  /* slide in only buttons which appear now; e-paper and slow CPUs
     would just smear */
  if (!button.IsVisible() && !HasEPaper() && !IsSlowCPU()) {
    if (!slide_timer.IsActive()) {
      slide_start = std::chrono::steady_clock::now();
      slide_timer.Schedule(std::chrono::milliseconds(16));
    }

    sliding[i] = true;
    button.Move(GetSlidePosition(i, 1));
  }

  button.ShowOnTop();
}

void
MenuBar::HideButton(unsigned i)
{
  assert(i < MAX_BUTTONS);

  if (sliding[i]) {
    sliding[i] = false;
    buttons[i].Move(targets[i]);
  }

  buttons[i].Hide();
}

void
MenuBar::OnResize(const PixelRect &rc)
{
  /* this is called each time the menu is updated; don't cut the
     animation short if nothing has moved */
  if (rc.left == area.left && rc.top == area.top &&
      rc.right == area.right && rc.bottom == area.bottom)
    return;

  slide_timer.Cancel();
  area = rc;

  for (unsigned i = 0; i < MAX_BUTTONS; ++i) {
    sliding[i] = false;
    targets[i] = GetButtonPosition(i, rc);
    buttons[i].Move(targets[i]);
  }
}

PixelRect
MenuBar::GetSlidePosition(unsigned i, double remaining) const noexcept
{
  PixelRect rc = targets[i];
  const bool portrait = area.GetHeight() > area.GetWidth();

  if (i >= 5)
    /* right column */
    rc.Offset(int(rc.GetWidth() * remaining), 0);
  else if (portrait)
    /* bottom row */
    rc.Offset(0, int(rc.GetHeight() * remaining));
  else
    /* left column */
    rc.Offset(-int(rc.GetWidth() * remaining), 0);

  return rc;
}

void
MenuBar::OnSlideTimer() noexcept
{
  const double t = std::min(1.0, (std::chrono::steady_clock::now() -
                                  slide_start) / SLIDE_DURATION);

  /* cubic ease-out */
  const double remaining = (1 - t) * (1 - t) * (1 - t);

  for (unsigned i = 0; i < MAX_BUTTONS; ++i) {
    if (!sliding[i])
      continue;

    buttons[i].Move(GetSlidePosition(i, remaining));
    if (t >= 1)
      sliding[i] = false;
  }

  if (t >= 1)
    slide_timer.Cancel();
}

void
MenuBar::BringToTop(UI::SingleWindow &parent) noexcept
{
  for (auto &button : buttons)
    if (button.IsVisible())
      parent.BringToTopBelowDialogs(button);
}

PixelRect
MenuBar::GetRemainingRectAboveBottomButtons(PixelRect rc) const noexcept
{
  const int bottom = rc.bottom;

  for (unsigned i = 0; i < MAX_BUTTONS; ++i) {
    if (!buttons[i].IsVisible())
      continue;

    /* not GetPosition(): the button may still be sliding in */
    const PixelRect button_rc = targets[i];
    if (button_rc.top < bottom && button_rc.bottom >= bottom)
      rc.bottom = std::min(rc.bottom, button_rc.top);
  }

  return rc;
}
