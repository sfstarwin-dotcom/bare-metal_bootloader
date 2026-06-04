.section ".text.boot"
.global _start

_start:
    mrs     x0, mpidr_el1       // Read CPU ID register
    and     x0, x0, #3          // Isolate the core number
    cbz     x0, master          // If Core 0, proceed to setup
    
halt:
    wfe                         // Put Cores 1, 2, and 3 to sleep
    b       halt

master:
    ldr     x0, =_start         // Point stack pointer to start memory location
    mov     sp, x0              // Set up the Stack Pointer

    // Clear BSS Section
    ldr     x1, =__bss_start
    ldr     w2, =__bss_size
clear_bss:
    cbz     w2, jump_to_c
    str     xzr, [x1], #8
    sub     w2, w2, #1
    cbnz    w2, clear_bss

jump_to_c:
    bl      main                // Jump out to your C main loop

hang:
    b       hang