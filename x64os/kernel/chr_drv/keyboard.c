#include "../../include/linux/types.h"
#include "../../include/linux/kernel.h"
#include "../../include/asm/io.h"

#define INV 0
#define CODE_PRINT_SCREEN_DOWN 0x87

typedef enum{
    KEY_NONE,
    KEY_ESC,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_0,
    KEY_MINUS,
    KEY_EQUAL,
    KEY_BACKSPACE,
    KEY_TAB,
    KEY_Q,
    KEY_W,
    KEY_E,
    KEY_R,
    KEY_T,
    KEY_Y,
    KEY_U,
    KEY_I,
    KEY_O,
    KEY_P,
    KEY_BRACKET_L,
    KEY_BRACKET_R,
    KEY_ENTER,
    KEY_CTRL_L,
    KEY_A,
    KEY_S,
    KEY_D,
    KEY_F,
    KEY_G,
    KEY_H,
    KEY_J,
    KEY_SEMICOLON,
    KEY_QUOTE,
    KEY_BACKQUOTE,
    KEY_SHIFT_L,
    KEY_BACKSLASH,
    KEY_Z,
    KEY_X,
    KEY_C,
    KEY_V,
    KEY_B,
    KEY_N,
    KEY_M,
    KEY_COMMA,
    KEY_POINT,
    KEY_SLASH,
    KEY_SHIFT_R,
    KEY_STAR,
    KEY_ALT_L,
    KEY_SPACE,
    KEY_CAPSLOCK,
    KEY_F1,
    KEY_F2,
    KEY_F3,
    KEY_F4,
    KEY_F5,
    KEY_F6,
    KEY_F7,
    KEY_F8,
    KEY_F9,
    KEY_F10,
    KEY_NUMLOCK,
    KEY_SCRLOCK,
    KEY_PAD_7,
    KEY_PAD_8,
    KEY_PAD_9,
    KEY_PAD_MINUS,
    KEY_PAD_4,
    KEY_PAD_5,
    KEY_PAD_6,
    KEY_PAD_PLUS,
    KEY_PAD_1,
    KEY_PAD_2,
    KEY_PAD_3,
    KEY_PAD_0,
    KEY_PAD_POINT,
    KEY_54,
    KEY_55,
    KEY_56,
    KEY_F11,
    KEY_F12,
    KEY_59,
    KEY_WIN_L,
    KEY_WIN_R,
    KEY_CLIPBOARD,
    KEY_5D,
    KEY_5E,
    KEY_PRINT_SCREEN
} key_index_t;

static char keymap[][4] = {
    {INV, INV, false, false},
    {0x1b, 0x1b, false, false},
    {'1', '!', false, false},
    {'2', '@', false, false},
    {'3', '#', false, false},
    {'4', '$', false, false},
    {'5', '%', false, false},
    {'6', '^', false, false},
    {'7', '&', false, false},
    {'8', '*', false, false},
    {'9', '(', false, false},
    {'0', ')', false, false},
    {'-', '_', false, false},
    {'=', '+', false, false},
    {'\b', '\b', false, false},
    {'\t', '\t', false, false},
    {'q', 'Q', false, false},
    {'w', 'W', false, false},
    {'e', 'E', false, false},
    {'r', 'R', false, false},
    {'t', 'T', false, false},
    {'y', 'Y', false, false},
    {'u', 'U', false, false},
    {'i', 'I', false, false},
    {'o', 'O', false, false},
    {'p', 'P', false, false},
    {'[', '{', false, false},
    {']', '}', false, false},
    {'\n', '\n', false, false},
    {INV, INV, false, false},
    {'a', 'A', false, false},
    {'s', 'S', false, false},
    {'d', 'D', false, false},
    {'f', 'F', false, false},
    {'g', 'G', false, false},
    {'h', 'H', false, false},
    {'j', 'J', false, false},
    {'k', 'K', false, false},
    {'l', 'L', false, false},
    {';', ':', false, false},
    {'\'', '”', false, false},
    {'`', '~', false, false},
    {INV, INV, false, false},
    {'\\', '|', false, false},
    {'z', 'Z', false, false},
    {'x', 'X', false, false},
    {'c', 'C', false, false},
    {'v', 'V', false, false},
    {'b', 'B', false, false},
    {'n', 'N', false, false},
    {'m', 'M', false, false},
    {',', '<', false, false},
    {'.', '>', false, false},
    {'/', '?', false, false},
    {INV, INV, false, false},
    {'*', '*', false, false},
    {INV, INV, false, false},
    {' ', ' ', false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {'7', INV, false, false},
    {'8', INV, false, false},
    {'9', INV, false, false},
    {'-', INV, false, false},
    {'4', INV, false, false},
    {'5', INV, false, false},
    {'6', INV, false, false},
    {'+', INV, false, false},
    {'1', INV, false, false},
    {'2', INV, false, false},
    {'3', INV, false, false},
    {'0', INV, false, false},
    {'.', 0x7f, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false},
    {INV, INV, false, false}
};

static bool capslock_state;
static bool scrlock_state;
static bool numlock_state;
static bool extcode_state;

#define ctrl_state (keymap[KEY_CTRL_L][2] || keymap[KEY_CTRL_L][3])
#define alt_state (keymap[KEY_ALT_L][2] || keymap[KEY_ALT_L][3])
#define shift_state (keymap[KEY_SHIFT_L][2] || keymap[KEY_SHIFT_R][2])

void keymap_handler(int idt_index){

    uchar ext = 2;
    uchar scancode = in_byte(0x60);

    if(scancode == 0xe0){
        extcode_state = true;
        return;
    }

    if(extcode_state){
        ext = 3;
        scancode |= 0xe000;
        extcode_state = false;
    }

    ushort makecode = (scancode & 0x7f);
    if(makecode == CODE_PRINT_SCREEN_DOWN){
        makecode = KEY_PRINT_SCREEN;
    }

    if(makecode > KEY_PRINT_SCREEN) return;
    bool breakcode = ((scancode & 0x0080) != 0);
    if(breakcode){
        keymap[makecode][ext] = false;
        return;
    }
    keymap[makecode][ext] = true;
    bool led = false;
    if(makecode == KEY_NUMLOCK){
        numlock_state = !numlock_state;
    } else if(makecode == KEY_CAPSLOCK){
        capslock_state = !capslock_state;
        led = true;
    } else if(makecode == KEY_SCRLOCK){
        scrlock_state = !scrlock_state;
        led = true;
    }

    bool shift = false;
    if(capslock_state){
        shift = !shift;
    }
    if(shift_state){
        shift = !shift; 
    }

    char ch = 0;
    if(ext == 3 && (makecode != KEY_SLASH)){
        ch = keymap[makecode][1];
    } else{
        ch = keymap[makecode][shift];
    }

    if(ch == INV)
        return;
    printk("%c",ch);
}