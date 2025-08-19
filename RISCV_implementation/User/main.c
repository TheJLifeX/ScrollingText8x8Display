#define CH32V003_I2C_IMPLEMENTATION
#define WS2812BSIMPLE_IMPLEMENTATION
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./ch32v003fun/ch32v003_i2c.h"
#include "./ch32v003fun/driver.h"
#include "./ch32v003fun/ws2812b_simple.h"
#include "data/Clean_code_func/colors_predefined.h"
#include "data/Clean_code_func/fonts8x8.h"
#define LED_PINS GPIOA, 2

//scroling function prototypes
typedef struct {
    const char* text;
    color_t color;
    uint16_t pixel_offset;   // how many columns have shifted so far
    uint16_t total_pixels;   // total columns to scroll through
    bool running;
} Scroller;
static const uint8_t* get_font_data(uint8_t ascii);
static uint16_t text_pixel_length(const char* s);
static inline uint16_t led_index(uint8_t row, uint8_t col);
static uint8_t column_for_text(const char* s, uint16_t col_index);
static void init_scroller(Scroller* sc, const char* text, color_t color);
static bool update_scroller(Scroller* sc);
void scroll_text(const char* text, color_t color, uint32_t speed_ms);

/***************************************************************************/
/***************************************************************************/
/***************************Scroling name************************************/
/***************************************************************************/
/***************************************************************************/

const uint8_t font_char_count = sizeof(font_chars) / sizeof(FontChar);

// Return pointer to 8-column glyph for ASCII, space if not found
static const uint8_t* get_font_data(uint8_t ascii) {
    for (uint8_t i = 0; i < font_char_count; i++) {
        if (font_chars[i].ascii == ascii) return font_chars[i].data;
    }
    return font_chars[0].data; // space
}

// Map (row, col) to LED index. Adjust if your matrix wiring differs.
// Here we assume row-major, left-to-right per row: index = row*8 + col.
// Each glyph is 8 columns + 1 column space. Add 8 trailing blanks so message fully exits.
static uint16_t text_pixel_length(const char* s) {
    if (!s || !*s) return 8;
    uint16_t units = 0;
    for (const char* p = s; *p; ++p) units++;
    return (uint16_t)(units * 9 + 8);
}

// Map row/col to LED index. Adjust if your matrix wiring is different.
static inline uint16_t led_index(uint8_t row, uint8_t col) {
    return (uint16_t)(8-row) * 8u + col; // row-major, left-to-right
}

// Get column bits from the text stream (8-bit column, bit7=top row)
static uint8_t column_for_text(const char* s, uint16_t col_index) {
    uint16_t unit = col_index / 9;   // which character
    uint16_t within = col_index % 9; // 0..7 glyph columns, 8 = spacer
    uint16_t len = 0;
    for (const char* p = s; *p; ++p) len++;
    if (unit >= len) return 0x00;

    const uint8_t* glyph = get_font_data((uint8_t)s[unit]);
    return (within < 8) ? glyph[within] : 0x00;
}

static void init_scroller(Scroller* sc, const char* text, color_t color) {
    sc->text = text ? text : "";
    sc->color = color;
    sc->pixel_offset = 0;
    sc->total_pixels = text_pixel_length(sc->text);
    sc->running = true;
}
static bool update_scroller(Scroller* sc) {
    if (!sc->running) return false;

    clear();

    // Render 8 columns, left-to-right display columns 0..7
    // Left-to-right scroll: new content enters from the left,
    // so display col x pulls from text column (pixel_offset + (7 - x))
    for (uint8_t x = 0; x < 8; ++x) {
        uint16_t text_col = sc->pixel_offset + (uint16_t)(7 - x);
        uint8_t col_bits = column_for_text(sc->text, text_col);
        for (uint8_t row = 0; row < 8; ++row) {
            if ((col_bits >> (7 - row)) & 0x01) {
                set_color(led_index(row, x), sc->color);
            }
        }
    }

    WS2812BSimpleSend(LED_PINS, (uint8_t *)led_array, NUM_LEDS * 3);

    // Advance one column per call
    sc->pixel_offset++;

    // Stop after message completely exits the 8x8 area
    if (sc->pixel_offset >= sc->total_pixels + 8) {
        sc->running = false;
    }

    return sc->running;
}

// speed_ms: delay per column shift (e.g., 40 -> ~25 columns/sec)
void scroll_text(const char* text, color_t color, uint32_t speed_ms) {
    Scroller sc;
    init_scroller(&sc, text, color);

    while (update_scroller(&sc)) {
        Delay_Ms(speed_ms);
    }
}

/***************************************************************************/
/***************************************************************************/
/***************************Scroling name************************************/
/***************************************************************************/
/***************************************************************************/
//Sorry for shit code:(
int main(void) {
    // Initialize hardware
    SystemInit();
    ADC_init();
    JOY_setseed_default();
    scroll_text("HELLO",appleColor,120);
    return 0;
}
