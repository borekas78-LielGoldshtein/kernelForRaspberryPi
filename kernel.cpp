#include "heap.h"
#include "ksd.h"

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

    //Wait while bit 4 says the receive buffer is empty
    while (*flags & (1u << 4))
    {

    }

    //Read the received character from the lowest 8 bits
    return static_cast<char>(*data & 0xFFu);
}

bool print(const char* text)
{
    //An uninitialized string has no text to print
    if (text == nullptr)
    {
        return false;
    }

    char previous = '\0';

    while (*text != '\0')
    {
        if (*text == '\n' && previous != '\r')
        {
            putChar('\r');
        }

        putChar(*text);
        previous = *text;
        text++;
    }

    return true;
}

bool print(const string& message)
{
    //Reuse the character pointer version without allocating
    return print(message.str());
}

bool input(string& inputText)
{
    if (inputText.str() == nullptr)
    {
        return false;
    }

    //Reuse the existing buffer for the next line
    inputText.clear();

    while (true)
    {
        char c = getChar();
        putChar(c);

        //Enter ends the input without adding the carriage return
        if (c == '\r')
        {
            return true;
        }

        if (!inputText.append(c))
        {
            //Discard the rest of the line before reporting the failure
            while (getChar() != '\r')
            {
            }
            return false;
        }
    }
}

void showHelp()
{
    print("\nAvailable commands:\nhelp \nversion\nexit \n\n");
}

void showVersion()
{
    print("\nVersion 0.0.1\n\n");
}

bool running = true;

void exit()
{
    print("\nBye bye :3\n");
    running = false;
}

//Each command name maps to a function that takes no arguments
struct Command
{
    const char* name;
    void (*handler)();
};

const Command commands[] =
{
    {"help", showHelp},
    {"version", showVersion},
    {"exit", exit}
};

bool runCommand(const string& text)
{
    //Find the first matching name and run its handler
    for (const Command& command : commands)
    {
        if (text == command.name)
        {
            command.handler();
            return true;
        }
    }

    return false;
}


//Use C linkage so boot.s can call this function by the name kernel_main
extern "C" void kernel_main()
{
    initHeap();

    string startingMessege = "Running...\ntype 'help' for commands...\n";
    string failMessege = "Fail :3\n";
    print(startingMessege);
    string userInput;

    //Allocate the input buffer once so repeated lines do not exhaust the heap
    if (!userInput.init(256))
    {
        print("Fail :3\n");
    }

    while (running)
    {
        //Read a new string and print it or report an input failure
        print("> ");
        if (input(userInput))
        {
            if (!runCommand(userInput))
            {
                print("\nInvalid input -> command: \"");
                print(userInput);
                print("\" does not exist.\nPlease type a valid command.\n\n");
            }
        }
        else
        {
            print(failMessege);
        }
    }
}
