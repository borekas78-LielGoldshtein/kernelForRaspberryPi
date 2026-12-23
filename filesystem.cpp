#include "filesystem.h"

const int NAMECHARLIMIT = 32;
const int CONTENTSIZELIMIT = 256;
const int MAXFILEAMOUNT = 16;
struct File
{
    bool inuse;
    char name[NAMECHARLIMIT];
    char contents[CONTENTSIZELIMIT];
    int nextFree;
};

File files[MAXFILEAMOUNT];
int freeHead = 0;

void initFilesystem()
{
    //Link every free slot and mark the end of the list
    freeHead = 0;
    for(int i = 0; i < MAXFILEAMOUNT; i++)
    {
        files[i].inuse = false;
        if (i == MAXFILEAMOUNT - 1)
        {
            files[i].nextFree = -1;
        }
        else
        {
            files[i].nextFree = i + 1;
        }
    }
}

bool createFile(const char *name)
{
    if(name == nullptr || name[0] == '\0')
    {
        return false;
    }

    //Leave room for the name's null terminator
    int length = 0;
    while(length < NAMECHARLIMIT && name[length] != '\0')
    {
        length++;
    }
    if(length == NAMECHARLIMIT)
    {
        return false;
    }

    //Reject a name already used by another file
    for(int i = 0; i < MAXFILEAMOUNT; i++)
    {
        if(files[i].inuse)
        {
            int j = 0;
            while(j < length && files[i].name[j] == name[j])
            {
                j++;
            }
            if(j == length && files[i].name[j] == '\0')
            {
                return false;
            }
        }
    }

    if(freeHead == -1)
    {
        return false;
    }

    //Remove the slot from the free list and initialize the file
    int slot = freeHead;
    freeHead = files[slot].nextFree;
    files[slot].inuse = true;
    files[slot].nextFree = -1;
    for(int i = 0; i <= length; i++)
    {
        files[slot].name[i] = name[i];
    }
    files[slot].contents[0] = '\0';
    return true;
}

//Find an exact file name without modifying the free list
static int findFile(const char* name)
{
    if(name == nullptr || name[0] == '\0')
    {
        return -1;
    }

    for(int i = 0; i < MAXFILEAMOUNT; i++)
    {
        if(files[i].inuse)
        {
            int j = 0;
            while(files[i].name[j] != '\0' && files[i].name[j] == name[j])
            {
                j++;
            }
            if(files[i].name[j] == '\0' && name[j] == '\0')
            {
                return i;
            }
        }
    }
    return -1;
}

bool writeFile(const char* name, const char* contents)
{
    int slot = findFile(name);
    if(slot == -1 || contents == nullptr)
    {
        return false;
    }

    //Check the complete size before replacing the existing contents
    int length = 0;
    while(length < CONTENTSIZELIMIT && contents[length] != '\0')
    {
        length++;
    }
    if(length == CONTENTSIZELIMIT)
    {
        return false;
    }

    for(int i = 0; i <= length; i++)
    {
        files[slot].contents[i] = contents[i];
    }
    return true;
}

const char* readFile(const char* name)
{
    int slot = findFile(name);
    return slot == -1 ? nullptr : files[slot].contents;
}

bool deleteFile(const char* name)
{
    int slot = findFile(name);
    if(slot == -1)
    {
        return false;
    }

    //Return the slot to the front of the free list
    files[slot].inuse = false;
    files[slot].nextFree = freeHead;
    freeHead = slot;
    return true;
}

int listFiles(void (*visit)(const char* name))
{
    if(visit == nullptr)
    {
        return -1;
    }

    int count = 0;
    for(int i = 0; i < MAXFILEAMOUNT; i++)
    {
        if(files[i].inuse)
        {
            visit(files[i].name);
            count++;
        }
    }
    return count;
}
