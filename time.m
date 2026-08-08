#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ __volatile__ ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void print_at(const char* str, int row, int col, unsigned char color) {
    volatile unsigned short* vga = (volatile unsigned short*)VGA_ADDRESS;
    int offset = row * VGA_WIDTH + col;
    while (*str) {
        vga[offset++] = (color << 8) | (*str++);
    }
}

void delay_one_second(void) {
    volatile int i;
    for (i = 0; i < 40000000; i++) {
        __asm__ __volatile__("nop");
    }
}

// Bare-metal Objective-C Class Interface
@interface SystemTimer
- (void)startRebootCountdown;
@end

@implementation SystemTimer

- (void)startRebootCountdown {
    int i;
    print_at("Objective-C Time triggered!", 10, 10, 0x0E);
    print_at("System will reboot in: ", 12, 10, 0x0C);

    for (i = 10; i > 0; i--) {
        char num[3] = {'0' + (i / 10), '0' + (i % 10), '\0'};
        if (i < 10) {
            num[0] = '0' + i;
            num[1] = ' ';
        }
        print_at(num, 12, 33, 0x0F);
        delay_one_second();
    }

    print_at("Rebooting now...", 14, 10, 0x0C);
    delay_one_second();

    // Pulse 8042 Keyboard Controller to trigger physical CPU reset
    outb(0x64, 0xFE);

    // Fallback triple-fault if 8042 fails
    __asm__ __volatile__("cli; hlt");
}

@end

// Raw memory buffer used as the instance storage
static unsigned char timer_buffer[64] __attribute__((aligned(4)));

void run_objc_time(void) {
    SystemTimer *timer = (SystemTimer *)timer_buffer;
    [timer startRebootCountdown];
}