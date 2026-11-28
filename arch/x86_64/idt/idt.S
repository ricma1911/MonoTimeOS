.intel_syntax noprefix

.data
idtr: 
    .short 0x0FFF # Limit (2 bytes) - the size of IDT - 1 in bytes
    .quad 0 # Base Address (8 bytes)
