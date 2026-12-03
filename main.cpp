#include "RoomDictionary.h"
#include <iostream>

void showPut(RoomDictionary& directory, unsigned key, const std::string& value)
{
    const bool inserted = directory.put(key, value);
    std::cout << "Put " << key << " (" << value << "), home bucket "
        << key % directory.bucketCount() << ": " << inserted
        << ", size = " << directory.size() << '\n';
}

void showFind(const RoomDictionary& directory, unsigned key)
{
    const auto value = directory.find(key);
    std::cout << "Find " << key << ", home bucket "
        << key % directory.bucketCount() << ": "
        << value.value_or("No value")
        << ", size = " << directory.size() << '\n';
}

void showErase(RoomDictionary& directory, unsigned key)
{
    const bool removed = directory.erase(key);
    std::cout << "Erase " << key << ": " << removed
        << ", size = " << directory.size() << '\n';
}

int main()
{
    RoomDictionary directory;
    std::cout << std::boolalpha << "Campus Room Directory\n"
        << "Bucket count: " << directory.bucketCount() << '\n'
        << "Initial size: " << directory.size() << "\n\n";

    showPut(directory, 10, "Library");
    showPut(directory, 17, "Tutoring");
    showPut(directory, 11, "Cafeteria");
    showPut(directory, 24, "Computer Lab");
    showFind(directory, 17);
    showFind(directory, 31);
    showPut(directory, 17, "Math Center");
    showFind(directory, 17);
    showErase(directory, 17);
    showFind(directory, 17);
    showFind(directory, 10);
    showFind(directory, 24);
    showErase(directory, 17);
    showPut(directory, 17, "Advising");
    showFind(directory, 17);
    return 0;
}
