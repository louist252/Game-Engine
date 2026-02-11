class MemoryAllocator {
public:
    /**
    * Constructor
    * @param slotSize size in bytes of each slot
    * @param slotCount total num of slots
    */
    MemoryAllocator(int slotSize, int slotCount);

    //Destructor
    ~MemoryAllocator();

    // Prevent copying
    MemoryAllocator(const MemoryAllocator&) = delete;
    MemoryAllocator& operator=(const MemoryAllocator&) = delete;

    /**
     * Allocate a slot from the pool
     * @return Slot ID (index) on success, -1 if pool is full
     */
    int alloc();

    /**
     * Free a previously allocated slot
     * @param id - The slot ID returned from alloc()
     */
    void freeSlot(int id);

    /**
     * Get a raw pointer to the memory at a given slot
     * @param id - The slot ID
     * @return Raw pointer to the slot's memory
     */
    void* getPtr(int id);

    /**
     * Get allocation statistics
     */
    int getUsedCount() const { return usedCount; }
    int getTotalCount() const { return slotCount; }

private:
    int slotSize;
    int slotCount;
    char* memory;
    bool* used;
    int usedCount; // Efficiently track usage
};