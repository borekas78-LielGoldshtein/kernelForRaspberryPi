class string
{
    private:
        char* buffer = nullptr;
        int length = 0;
        int capacity = 0;

    public:
        //A default string has no allocated buffer until init succeeds
        string() = default;

        //Allocate a buffer and initialize an empty string
        bool init(int capacity);

        //Add a character
        bool append(char character);

        //Empty the string without releasing its buffer
        void clear();

        //Access the text and its length
        const char* str() const;

        int getLength() const;

        //Prevent copies from sharing the same buffer
        string(const string&) = delete;
        string& operator=(const string&) = delete;

        //Create a string from text or replace text in an existing buffer
        string(const char* text);
        bool operator=(const char* text);
        //Compare string contents without copying either buffer
        bool operator==(const string& text) const;
        //Compare directly with null-terminated text without allocating
        bool operator==(const char* text) const;
};
