#include "heap.h"

//Reserve 65536 bytes (64 KiB) for the heap
const int HEAPCAPACITY = 65536;

//Align the heap and allocation
const int ALLIGNMENT = 16;
alignas(ALLIGNMENT) unsigned char heap[HEAPCAPACITY];

//The next allocation starts at or after this byte offset
Size offset = 0;

void initHeap()
{
    //Resetting the heap allows its storage to be reused
    offset = 0;
}

void* heapAllocate(Size size)
{
    Size padding = 0;

    //Give a zero byte request at least one byte.
    if(size == 0)
    {
        size = 1;
    }

    //The remainder tells us how far offset is past the last alignment boundary
    Size remainder = offset % ALLIGNMENT;

    //Reject an invalid offset before subtracting it from the capacity
    if(offset > HEAPCAPACITY)
    {
        return nullptr;
    }
    else
    {
        Size remainingSpace = HEAPCAPACITY - offset;

        //Skip bytes if needed so the allocation starts on an aligned address
        if(remainder == 0)
        {
            padding = 0;
        }
        else
        {
            padding = ALLIGNMENT - remainder;
        }

        //Check padding and size separately before advancing the offset
        if(padding > remainingSpace)
        {
            return nullptr;
        }

        remainingSpace -= padding;

        if(size > remainingSpace)
        {
            return nullptr;
        }

        offset += padding;

        unsigned char* start = &heap[offset];

        //Reserve these bytes
        offset += size;

        return start;
    }
}
