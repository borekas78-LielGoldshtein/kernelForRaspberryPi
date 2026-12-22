//Reset the heap so its storage can be reused
void initHeap();
//Use the same unsigned type as sizeof for byte counts
using Size = decltype(sizeof(0));
//Reserve aligned heap storage or return nullptr if there is not enough room
void* heapAllocate(Size size);
