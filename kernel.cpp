using u32 = unsigned int;

constexpr unsigned long UART_BASE = 0x09000000;

void put_char(char c)
{
    auto* data = reinterpret_cast<volatile u32*>(UART_BASE);
    auto* flags = reinterpret_cast<volatile u32*>(UART_BASE + 0x18);

    while (*flags & (1u << 5))
    {

    }

    *data = static_cast<u32>(c);
}

extern "C" void kernel_main()
{
    const char* message = "Hello from my kernel!\r\n";

    while (*message)
    {
        put_char(*message++);
    }

    for (;;)
    {
        asm volatile("wfe");
    }
}
