#include "screen.h"

#define VGA_WIDTH   80
#define VGA_HEIGHT  25
#define VGA_MEMORY  0xB8000

typedef struct {
    uint16_t buffer[80 * 25];
    uint16_t cursor_x;
    uint16_t cursor_y;
    uint8_t  foreground;
    uint8_t  background;
    uint8_t  initialized;
} virtual_screen_t;

static virtual_screen_t screens[SCREEN_COUNT];
static uint8_t               current_screen = SCREEN_TERMINAL;
static uint16_t              cursor_x = 0;
static uint16_t              cursor_y = 0;
static uint8_t               foreground = VGA_LIGHT_GRAY;
static uint8_t               background = VGA_BLACK;
static volatile uint16_t     *video = (volatile uint16_t *)VGA_MEMORY;

static inline void  outb(uint16_t   port, uint8_t   value) {
    __asm__ volatile(
        "outb %0, %1" 
        : 
        : "a"(value), "Nd"(port)
    );
}

static void screen_update_cursor(void) {
    uint16_t    position = cursor_y * VGA_WIDTH + cursor_x;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(position & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((position >> 8) & 0xFF));
}

static uint16_t vga_entry(char character) {
    uint8_t attribute = (background << 4) | foreground;

    return ((uint16_t)attribute << 8) | (uint8_t)character;
}

static void screen_initialize(uint8_t    screen_id) {
    virtual_screen_t    *screen = &screens[screen_id];

    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        uint8_t  attribute = (VGA_BLACK << 4) | VGA_LIGHT_GRAY;
        screen->buffer[i] = ((uint16_t)attribute << 8) | ' ';
    }

    screen->cursor_x = 0;
    screen->cursor_y = 0;
    screen->foreground = VGA_LIGHT_GRAY;
    screen->background = VGA_BLACK;
    screen->initialized = 1;
}

void    screen_set_color(uint8_t    foreg, uint8_t  backg) {
    foreground = foreg & 0x0F;
    background = backg & 0x0F;
}

void    screen_set_cursor(uint16_t  x, uint16_t y) {
    if (x < VGA_WIDTH && y < VGA_HEIGHT) {
        cursor_x = x;
        cursor_y = y;

        screen_update_cursor();
    }
}

void    screen_clear(void) {
    for (int i = 0; i < (VGA_WIDTH * VGA_HEIGHT); i++)
        video[i] = vga_entry(' ');
    cursor_x = 0;
    cursor_y = 0;

    screen_update_cursor();
}

static void screen_scroll(void) {
    for (int y = 1; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++)
            video[(y - 1) * VGA_WIDTH + x] = video[y * VGA_WIDTH + x];
    }

    for (int x = 0; x < VGA_WIDTH; x++)
        video[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ');
    
    cursor_y = VGA_HEIGHT - 1;
}

static void screen_put_char(char character) {
    if (character == '\b') {
        if (cursor_x == 0 && cursor_y == 0)
            return;

        // Move one position backwards
        if (cursor_x > 0)
            cursor_x--;
        else {
            cursor_y--;
            cursor_x = VGA_WIDTH - 1;
        }

        // Erase the character at the cursor
        video[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(' ');
    }
    else if (character == '\n') {
        cursor_x = 0;
        cursor_y++;
    }
    else if (character == '\r')
        cursor_x = 0;
    else if (character == '\t') {
        uint16_t spaces = 4 - (cursor_x % 4);
        for (uint16_t i = 0; i < spaces; i++) {
            video[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(' ');
            cursor_x++;
            if (cursor_x >= VGA_WIDTH) {
                cursor_x = 0;
                cursor_y++;
                if (cursor_y >= VGA_HEIGHT)
                    screen_scroll();
            }
        }
    }
    else {
        video[cursor_y * VGA_WIDTH + cursor_x] = vga_entry(character);
        cursor_x++;
    }
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    if (cursor_y >= VGA_HEIGHT)
        screen_scroll();

    screen_update_cursor();
}

void screen_write_char(char character)
{
    screen_put_char(character);
}

void    screen_write(const char *txt) {
    for (int i = 0; txt[i] != '\0'; i++)
        screen_put_char(txt[i]);
}

void    screen_switch(uint8_t    screen_id) {
    if (screen_id >= SCREEN_COUNT || screen_id == current_screen)
        return;

    // Save the currently displayed screen
    virtual_screen_t    *old_screen = &screens[current_screen];

    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        old_screen->buffer[i] = video[i];

    old_screen->cursor_x    = cursor_x;
    old_screen->cursor_y    = cursor_y;
    old_screen->foreground  = foreground;
    old_screen->background  = background;
    old_screen->initialized = 1;

    // Initialize the destination screen if this is its first use
    if (!screens[screen_id].initialized)
        screen_initialize(screen_id);

    // Switch to the destination screen
    current_screen = screen_id;

    virtual_screen_t    *new_screen = &screens[current_screen];

    for(int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++)
        video[i] = new_screen->buffer[i];

    cursor_x    = new_screen->cursor_x;
    cursor_y    = new_screen->cursor_y;
    foreground  = new_screen->foreground;
    background  = new_screen->background;

    screen_update_cursor();
}

uint8_t  screen_get_current(void) {
    return current_screen;
}
