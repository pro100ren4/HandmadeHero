#pragma once

#include <cstdint>
typedef int8_t  i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float  f32;
typedef double f64;

typedef int32_t b32;

struct FrameBuffer { 
  u32 *pixels = NULL;
  int width = 0;
  int height = 0;
};

union Color {
  u32 data;
  struct {
    u8 r, g, b, a;
  };
};

void game_update_and_render(FrameBuffer *fb, u64 time);

