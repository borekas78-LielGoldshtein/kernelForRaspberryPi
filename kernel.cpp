#include "heap.h"
#include "ksd.h"
#include "filesystem.h"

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

bool textEquals(const char* a, const char* b)
{
    while (*a != '\0' && *a == *b)
    {
        a++;
        b++;
    }

    return *a == *b;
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

void showHelp(const char* arguments)
{
    if(textEquals(arguments, ""))
    {
        print("\nAvailable commands:\nhelp <command>\nversion\nexit\ncreate <name>\nwrite <name> [contents]\nread <name>\nls\ndelete <name>\n\n");
    }
    if(textEquals(arguments, "help"))
    {
        print("\nType a command name following 'help' to get it's description\n\n");
    }
    if(textEquals(arguments, "version"))
    {
        print("\nPrints the system version\n\n");
    }
    if(textEquals(arguments, "exit"))
    {
        print("\nExit the os\n\n");
    }
    if(textEquals(arguments, "create") || textEquals(arguments, "write") ||
       textEquals(arguments, "read") || textEquals(arguments, "ls") ||
       textEquals(arguments, "delete"))
    {
        print("\ncreate <name>, write <name> [contents], read <name>, ls, delete <name>\n\n");
    }
}

void showVersion(const char* arguments)
{
    print("\nBatonOs - Etude0.4\n\n");
}

bool running = true;

void exit(const char* arguments)
{
    print("\nBye bye :3\n");
    running = false;
}

//Copy one file name and return the text after its first separating space
bool parseFileName(const char* arguments, char* name, const char*& rest)
{
    int length = 0;
    while(arguments[length] != '\0' && arguments[length] != ' ')
    {
        if(length == 31)
        {
            return false;
        }
        name[length] = arguments[length];
        length++;
    }
    if(length == 0)
    {
        return false;
    }
    name[length] = '\0';
    rest = arguments + length;
    if(*rest == ' ')
    {
        rest++;
    }
    return true;
}

//Commands with one name permit trailing spaces but not another argument
bool onlySpaces(const char* text)
{
    while(*text == ' ')
    {
        text++;
    }
    return *text == '\0';
}

void createCommand(const char* arguments)
{
    char name[32];
    const char* rest;
    if(!parseFileName(arguments, name, rest) || !onlySpaces(rest))
    {
        print("\nUsage: create <name>\n\n");
    }
    else if(!createFile(name))
    {
        print("\nCreate failed: duplicate name or filesystem full\n\n");
    }
    else
    {
        print("\nFile created\n\n");
    }
}

void writeCommand(const char* arguments)
{
    char name[32];
    const char* contents;
    if(!parseFileName(arguments, name, contents))
    {
        print("\nUsage: write <name> [contents]\n\n");
    }
    else if(!writeFile(name, contents))
    {
        print("\nWrite failed: file not found or contents too long\n\n");
    }
    else
    {
        print("\nFile written\n\n");
    }
}

void readCommand(const char* arguments)
{
    char name[32];
    const char* rest;
    if(!parseFileName(arguments, name, rest) || !onlySpaces(rest))
    {
        print("\nUsage: read <name>\n\n");
        return;
    }

    const char* contents = readFile(name);
    if(contents == nullptr)
    {
        print("\nRead failed: file not found\n\n");
        return;
    }
    print("\n");
    print(contents);
    print("\n\n");
}

void printFileName(const char* name)
{
    print(name);
    print("\n");
}

void listCommand(const char* arguments)
{
    if(!onlySpaces(arguments))
    {
        print("\nUsage: ls\n\n");
        return;
    }

    print("\n");
    if(listFiles(printFileName) == 0)
    {
        print("No files\n");
    }
    print("\n");
}

void deleteCommand(const char* arguments)
{
    char name[32];
    const char* rest;
    if(!parseFileName(arguments, name, rest) || !onlySpaces(rest))
    {
        print("\nUsage: delete <name>\n\n");
    }
    else if(!deleteFile(name))
    {
        print("\nDelete failed: file not found\n\n");
    }
    else
    {
        print("\nFile deleted\n\n");
    }
}

//Each command name maps to a function that receives the remaining text
struct Command
{
    const char* name;
    void (*handler)(const char* arguments);
};

const Command commands[] =
{
    {"help", showHelp},
    {"version", showVersion},
    {"exit", exit},
    {"create", createCommand},
    {"write", writeCommand},
    {"read", readCommand},
    {"ls", listCommand},
    {"delete", deleteCommand}
};

bool runCommand(const string& text)
{
    const char* characters = text.str();
    if (characters == nullptr)
    {
        return false;
    }

    //Find the command boundary and skip spaces before the arguments
    const char* arguments = characters;
    while (*arguments != '\0' && *arguments != ' ')
    {
        arguments++;
    }
    const char* commandEnd = arguments;
    while (*arguments == ' ')
    {
        arguments++;
    }

    //Find the first matching name and run its handler
    for (const Command& command : commands)
    {
        const char* inputName = characters;
        const char* commandName = command.name;
        while (inputName != commandEnd && *commandName != '\0' && *inputName == *commandName)
        {
            inputName++;
            commandName++;
        }

        if (inputName == commandEnd && *commandName == '\0')
        {
            command.handler(arguments);
            return true;
        }
    }

    print("\nInvalid input -> command: \"");
    for (const char* c = characters; c != commandEnd; c++)
    {
        putChar(*c);
    }
    print("\" does not exist.\nPlease type a valid command.\n\n");
    return false;
}


//Use C linkage so boot.s can call this function by the name kernel_main
extern "C" void kernel_main()
{
    initHeap();
    initFilesystem();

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

            }
        }
        else
        {
            print(failMessege);
        }
    }
}
