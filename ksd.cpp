#include "ksd.h"
#include "heap.h"

bool string::init(int capacity)
{
    //Reject repeated initialization and capacities that cannot hold a terminator
    if(buffer != nullptr || capacity <= 0)
    {
        return false;
    }

    //Reserve the buffer from the kernel heap
    buffer = static_cast<char*>(heapAllocate(capacity));

    if(buffer == nullptr)
    {
        return false;
    }

    //Start with an empty null-terminated string
    this->capacity = capacity;
    length = 0;
    buffer[0] = '\0';

    return true;
}

bool string::append(char character)
{
    //A null character is reserved for the end of the string
    if(character == '\0')
    {
        return false;
    }

    //Treat the delete character as a request to remove the last character
    if(character == '\x7f')
    {
        if (buffer == nullptr)
        {
            return false;
        }

        if (length > 0)
        {
            length--;
            buffer[length] = '\0';
        }

        return true;
    }

    //Leave one byte available for the null terminator
    if(length < capacity - 1)
    {
        buffer[length] = character;
        length++;
        buffer[length] = '\0';
    }
    else
    {
        return false;
    }

    return true;
}

void string::clear()
{
    //Keep the existing buffer but make its contents an empty string
    if (buffer != nullptr)
    {
        length = 0;
        buffer[0] = '\0';
    }
}

const char* string::str() const
{
    return buffer;
}

int string::getLength() const
{
    return length;
}

string::string(const char* text)
{
    //Leave the string uninitialized when there is no input text
    if (text == nullptr)
    {
        return;
    }

    int count = 0;

    while (text[count] != '\0')
    {
        //Leave room for the terminator
        if (count >= 65535)
        {
            return;
        }

        count++;
    }

    //Allocate space for all characters and the terminator
    if (!init(count + 1))
    {
        return;
    }

    for (int i = 0; i < count; i++)
    {
        append(text[i]);
    }
}

bool string::operator=(const char* text)
{
    //Assignment reuses an existing buffer and requires valid input text
    if (buffer == nullptr || text == nullptr)
    {
        return false;
    }

    int count = 0;

    //Check that the entire text fits before changing the buffer
    while (text[count] != '\0')
    {
        if (count >= capacity - 1)
        {
            return false;
        }

        count++;
    }

    for (int i = 0; i < count; i++)
    {
        buffer[i] = text[i];
    }

    //Update the length and terminate the copied text
    length = count;
    buffer[length] = '\0';
    return true;
}

bool string::operator==(const string& text) const
{
    //An uninitialized string only equals another uninitialized string
    if (buffer == nullptr || text.buffer == nullptr)
    {
        return buffer == text.buffer;
    }

    if (length != text.length)
    {
        return false;
    }

    for (int i = 0; i < length; i++)
    {
        if (buffer[i] != text.buffer[i])
        {
            return false;
        }
    }
    return true;
}

bool string::operator==(const char* text) const
{
    //A null pointer only matches an uninitialized string
    if (buffer == nullptr || text == nullptr)
    {
        return buffer == text;
    }

    for (int i = 0; i < length; i++)
    {
        if (buffer[i] != text[i])
        {
            return false;
        }
    }

    return text[length] == '\0';
}
