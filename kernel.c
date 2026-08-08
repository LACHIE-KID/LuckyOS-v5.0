#define VGA_ADDRESS 0xB8000
#define VGA_WIDTH 80
#define VGA_HEIGHT 25

// Linker reference to the main OS function in os.c
extern void os_main(void);

void kernel_main(void) {
    // Clear VGA text screen
    volatile unsigned short* vga = (volatile unsigned short*)VGA_ADDRESS;
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i] = (0x07 << 8) | ' ';
    }

    // Hand control over to os.c
    os_main();
}