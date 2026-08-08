#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

// External Objective-C runner from time.m
extern void run_objc_time(void);

// Hardware I/O Helpers
static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ __volatile__ ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ __volatile__ ("outb %0, %1" : : "a"(val), "Nd"(port));
}

// Scancode to ASCII Maps (Lower & Upper)
static const char scancode_ascii_lower[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
     0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',   0,
   '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',   0, '*',   0, ' '
};

static const char scancode_ascii_upper[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
  '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
     0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',   0,
   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?',   0, '*',   0, ' '
};

static int shift_pressed = 0;
static int cursor_row = 0;
static int cursor_col = 0;
static unsigned int prng_state = 12345;

// Simple Pseudo-Random Number Generator
unsigned int rand(void) {
    prng_state = prng_state * 1103515245 + 12345;
    return (unsigned int)(prng_state / 65536) % 32768;
}

void clear_screen(void) {
    volatile unsigned short* vga = (volatile unsigned short*)VGA_ADDRESS;
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i] = (0x07 << 8) | ' ';
    }
    cursor_row = 0;
    cursor_col = 0;
}

void print_str(const char* str, unsigned char color) {
    volatile unsigned short* vga = (volatile unsigned short*)VGA_ADDRESS;
    while (*str) {
        if (*str == '\n') {
            cursor_row++;
            cursor_col = 0;
        } else if (*str == '\b') {
            if (cursor_col > 0) {
                cursor_col--;
                vga[cursor_row * VGA_WIDTH + cursor_col] = (color << 8) | ' ';
            }
        } else {
            vga[cursor_row * VGA_WIDTH + cursor_col] = (color << 8) | (*str);
            cursor_col++;
            if (cursor_col >= VGA_WIDTH) {
                cursor_col = 0;
                cursor_row++;
            }
        }
        if (cursor_row >= VGA_HEIGHT) {
            clear_screen();
        }
        str++;
    }
}

char get_char(void) {
    while (1) {
        if (inb(0x64) & 1) {
            unsigned char scancode = inb(0x60);
            
            // Left Shift (0x2A) / Right Shift (0x36)
            if (scancode == 0x2A || scancode == 0x36) {
                shift_pressed = 1;
                continue;
            } else if (scancode == 0xAA || scancode == 0xB6) {
                shift_pressed = 0;
                continue;
            }

            if (!(scancode & 0x80)) {
                char c = shift_pressed ? scancode_ascii_upper[scancode] : scancode_ascii_lower[scancode];
                if (c != 0) return c;
            }
        }
    }
}

int strcmp(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

int strncmp(const char* s1, const char* s2, int n) {
    while (n > 0 && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }
    if (n == 0) return 0;
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

void sleep(int iterations) {
    for (volatile int i = 0; i < iterations * 10000000; i++) {
        __asm__ __volatile__("nop");
    }
}

void play_sound(unsigned int nFrequence) {
    unsigned int Div = 1193180 / nFrequence;
    outb(0x43, 0xb6);
    outb(0x42, (unsigned char)(Div));
    outb(0x42, (unsigned char)(Div >> 8));

    unsigned char tmp = inb(0x61);
    if (tmp != (tmp | 3)) {
        outb(0x61, tmp | 3);
    }
}

void nosound(void) {
    unsigned char tmp = inb(0x61) & 0xFC;
    outb(0x61, tmp);
}

void beep(unsigned int freq, int duration) {
    play_sound(freq);
    sleep(duration);
    nosound();
}

// Execute Shell Commands
void execute_command(const char* cmd) {
    print_str("\n", 0x07);

    if (strcmp(cmd, "help") == 0) {
        print_str("--- Lucky OS v5.0 Commands ---\n", 0x0E);
        print_str("matrix, calc, beep, sysinfo, palette, repeat\n", 0x0B);
        print_str("reboot, panic, roll, flip, ASCII, memory, name p\n", 0x0B);
        print_str("lock, cyber, disco, align, clear, time\n", 0x0B);
    } 
    else if (strcmp(cmd, "matrix") == 0) {
        clear_screen();
        for (int i = 0; i < 300; i++) {
            char ch = (rand() % 93) + 33;
            int r = rand() % 25;
            int c = rand() % 80;
            volatile unsigned short* vga = (volatile unsigned short*)VGA_ADDRESS;
            vga[r * 80 + c] = (0x02 << 8) | ch;
        }
        print_str("\nWake up, Neo...\n", 0x0A);
    }
    else if (strcmp(cmd, "calc") == 0) {
        print_str("Lucky Math Engine:\n", 0x0E);
        print_str(" 128 * 4 = 512\n 1024 / 8 = 128\n 0x1F + 0x01 = 0x20\n", 0x0F);
    }
    else if (strcmp(cmd, "beep") == 0) {
        print_str("Playing 8-bit boot chime...\n", 0x0E);
        beep(440, 1);
        beep(554, 1);
        beep(659, 1);
        beep(880, 2);
    }
    else if (strcmp(cmd, "sysinfo") == 0) {
        print_str("OS Name: Lucky OS v5.0\n", 0x0B);
        print_str("Architecture: x86 32-Bit Protected Mode\n", 0x0B);
        print_str("VGA Mode: 80x25 Text Mode (0xB8000)\n", 0x0B);
        print_str("Language: C + Assembly + Objective-C\n", 0x0B);
    }
    else if (strcmp(cmd, "palette") == 0) {
        print_str("VGA Color Map:\n", 0x0F);
        for (unsigned char i = 0; i < 16; i++) {
            print_str("COLOR ", i);
        }
        print_str("\n", 0x07);
    }
    else if (strncmp(cmd, "repeat ", 7) == 0) {
        print_str(cmd + 7, 0x0A);
        print_str("\n", 0x07);
    }
    else if (strcmp(cmd, "repeat") == 0) {
        print_str("Usage: repeat <word_or_phrase>\n", 0x0E);
    }
    else if (strcmp(cmd, "reboot") == 0) {
        print_str("Resetting x86 CPU via 8042 controller...\n", 0x0C);
        sleep(1);
        outb(0x64, 0xFE);
    }
    else if (strcmp(cmd, "panic") == 0) {
        clear_screen();
        print_str("*** KERNEL PANIC ***\n", 0x4F);
        print_str("CRITICAL_PROCESS_DIED at 0x00100000\n", 0x4F);
        print_str("System halted to prevent corruption.\n", 0x4F);
        __asm__ __volatile__("cli; hlt");
    }
    else if (strcmp(cmd, "roll") == 0) {
        int roll = (rand() % 6) + 1;
        print_str("You rolled a D6: ", 0x0E);
        char res[2] = {'0' + roll, '\0'};
        print_str(res, 0x0A);
        print_str("\n", 0x07);
    }
    else if (strcmp(cmd, "flip") == 0) {
        if (rand() % 2 == 0) {
            print_str("Coin flip result: HEADS\n", 0x0E);
        } else {
            print_str("Coin flip result: TAILS\n", 0x0E);
        }
    }
    else if (strcmp(cmd, "ASCII") == 0 || strcmp(cmd, "ascii") == 0) {
        print_str("  _        _  _      _   _ \n", 0x0B);
        print_str(" | |  _  _| |/ /_  _| | | |\n", 0x0B);
        print_str(" | |_| |_|   <| || | |_| |\n", 0x0B);
        print_str(" |____\\___|_|\\_\\\\_, |\\___/ \n", 0x0B);
        print_str("                |__/       \n", 0x0B);
    }
    else if (strcmp(cmd, "memory") == 0) {
        print_str("Base RAM Address: 0x00000000\n", 0x0A);
        print_str("Kernel Loaded:   0x00100000\n", 0x0A);
        print_str("VGA Buffer:      0x000B8000\n", 0x0A);
        print_str("Stack Pointer:   0x00090000\n", 0x0A);
    }
    else if (strcmp(cmd, "name p") == 0) {
        print_str("User: lachie (Superuser/Root on Lucky OS)\n", 0x0D);
    }
    else if (strcmp(cmd, "lock") == 0) {
        clear_screen();
        print_str("SYSTEM LOCKED. Press ENTER to unlock...\n", 0x0C);
        while (get_char() != '\n');
        print_str("Unlocked!\n", 0x0A);
    }
    else if (strcmp(cmd, "cyber") == 0) {
        print_str("[LUCKY_OS_V5] :: CYBERPUNK MODE ENGAGED\n", 0x0D);
        print_str(">>> NET_LINK: ACTIVE\n>>> FIREWALL: DISABLED\n", 0x0B);
    }
    else if (strcmp(cmd, "disco") == 0) {
        volatile unsigned short* vga = (volatile unsigned short*)VGA_ADDRESS;
        for (int j = 0; j < 5; j++) {
            for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
                vga[i] = ((rand() % 16) << 12) | (' ');
            }
            sleep(1);
        }
        clear_screen();
        print_str("Disco mode finished!\n", 0x0E);
    }
    else if (strcmp(cmd, "align") == 0) {
        clear_screen();
        cursor_row = 12;
        cursor_col = 30;
        print_str("+--- CENTER ---+", 0x0F);
        cursor_row = 14;
        cursor_col = 0;
    }
    else if (strcmp(cmd, "clear") == 0) {
        clear_screen();
    } 
    else if (strcmp(cmd, "time") == 0) {
        run_objc_time();
    } 
    else if (cmd[0] != '\0') {
        print_str("Unknown command. Type 'help'.\n", 0x0C);
    }
}

void os_main(void) {
    clear_screen();
    print_str("=======================================\n", 0x0B);
    print_str("         Welcome to Lucky OS v5.0      \n", 0x0E);
    print_str("=======================================\n\n", 0x0B);

    char buffer[64];
    int buf_idx = 0;

    print_str("LuckyOS> ", 0x0A);

    while (1) {
        char c = get_char();

        if (c == '\n') {
            buffer[buf_idx] = '\0';
            execute_command(buffer);
            buf_idx = 0;
            print_str("LuckyOS> ", 0x0A);
        } else if (c == '\b') {
            if (buf_idx > 0) {
                buf_idx--;
                print_str("\b", 0x07);
            }
        } else if (buf_idx < 63) {
            buffer[buf_idx++] = c;
            char temp[2] = {c, '\0'};
            print_str(temp, 0x0F);
        }
    }
}