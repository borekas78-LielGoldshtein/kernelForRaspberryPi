#include "heap.h"

//Shorten unsigned int name for easier use
using u32 = unsigned int;

//QEMU starting adress of it's emulated UART
constexpr unsigned long UART_BASE = 0x09000000;

//Function to send a char
void putChar(char c)
{
    //Point to UART's data register
    //Writing to this address sends data through the UART
    auto* data = reinterpret_cast<volatile u32*>(UART_BASE);

    //Pointer to the URAT's flag register which is 0x18 bytes after it's base
    auto* flags = reinterpret_cast<volatile u32*>(UART_BASE + 0x18);

    //Check bit 5 of the flag register - if the bit is 1 then the buffer is full
    while (*flags & (1u << 5))
    {

    }

    //Write the char to the data register to transmit it
    *data = static_cast<u32>(c);

}

//Function to get a char
char getChar()
{
    auto* data = reinterpret_cast<volatile u32*>(UART_BASE);
    auto* flags = reinterpret_cast<volatile u32*>(UART_BASE + 0x18);

    //Check bit 4 of the flag register - if the bit is 1 then the buffer is full
    while (*flags & (1u << 4))
    {

    }

    //Read the received character from the lowest 8 bits.
    return static_cast<char>(*data & 0xFFu);
}





//Use C linkage so boot.s can call this function by the name kernel_main.
extern "C" void kernel_main()
{
    //Initializes the heap
    initHeap();

    //A pointer to the first char of this messege
    const char* message = "Running...\r\n";

}
