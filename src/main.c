#define PERIPHERAL_BASE 0x3F000000
#define GPIO_BASE        (PERIPHERAL_BASE + 0x200000)

#define GPFSEL2         (*(volatile unsigned int*)(GPIO_BASE + 0x08))
#define GPSET0          (*(volatile unsigned int*)(GPIO_BASE + 0x1C))
#define GPCLR0          (*(volatile unsigned int*)(GPIO_BASE + 0x28))

void delay(int count) {
    while(count--) {
        asm volatile("nop");
    }
}

void main() {
    // Configure GPIO 29 as Output
    GPFSEL2 &= ~(7 << 27); 
    GPFSEL2 |= (1 << 27);  

    // Toggle LED infinitely
    while(1) {
        GPSET0 = (1 << 29);
        delay(500000);
        GPCLR0 = (1 << 29);
        delay(500000);
    }
}