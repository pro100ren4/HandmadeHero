#include "handmade.h"

void r_draw_pixel(FrameBuffer *fb,
                int x, int y,
                Color c)
{
  if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
    return;

  fb->pixels[y * fb->width + x] = c.data;
}

void r_clear(FrameBuffer *fb, Color c) {
  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      r_draw_pixel(fb, x, y, c);
    }
  }
}

void r_draw_circle(FrameBuffer *fb, int cx, int cy, int radius, Color c) {
  const int radius_sq = radius * radius;

  for (int y = -radius; y <= radius; ++y) {
    for (int x = -radius; x <= radius; ++x) {
      if (x * x + y * y <= radius_sq) {
        r_draw_pixel(fb, cx + x, cy + y, c);
      }
    }
  }
}

void game_update_and_render(FrameBuffer *fb, u64 time) { 
  // Background gradient.
  Color color = {};
  color.a = 255;
  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      color.b = (uint8_t)(x * 255 / fb->width);
      color.r = (uint8_t)(y * 255 / fb->height);
      color.g = 40;

      r_draw_pixel(fb, x, y, color);
    }
  }

  // Animated circle.
  const int cx = fb->width / 2 + (int)(200 * SDL_sin(time * 0.001));
  const int cy = fb->height / 2;

  Color circle_color = {}; 
  circle_color.data = 0xFF00FFFF;

  r_draw_circle(fb, cx, cy, 80, circle_color);
}
