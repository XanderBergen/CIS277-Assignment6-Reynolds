#include "RoomDictionary.h"
#include <iostream>
#include <cstdlib>

// Unlike assert, these checks remain active in release builds.
void check(bool condition, const char* description)
{
    if (!condition)
    {
        std::cerr << "FAIL: " << description << '\n';
        std::exit(EXIT_FAILURE);
    }
    std::cout << "PASS: " << description << '\n';
}

void testClassroomSequence()
{
    RoomDictionary d;
    check(d.size() == 0 && d.bucketCount() == 7, "Default empty directory");
    check(d.put(10, "Library") && d.size() == 1, "Insert 10");
    check(d.put(17, "Tutoring") && d.size() == 2, "Insert 17");
    check(d.put(11, "Cafeteria") && d.size() == 3, "Insert 11");
    check(d.put(24, "Computer Lab") && d.size() == 4, "Insert 24");
    check(d.find(17) == "Tutoring" && d.size() == 4, "Find 17");
    check(!d.find(31).has_value() && d.size() == 4, "Missing colliding key 31");
    check(!d.put(17, "Math Center") && d.find(17) == "Math Center"
        && d.size() == 4, "Update 17 without increasing size");
    check(d.erase(17) && !d.find(17).has_value() && d.size() == 3, "Erase 17");
    check(d.find(10) == "Library" && d.find(24) == "Computer Lab"
        && d.find(11) == "Cafeteria" && d.size() == 3, "Other entries survive");
    check(!d.erase(17) && d.size() == 3, "Erase missing 17 again");
    check(d.put(17, "Advising") && d.find(17) == "Advising"
        && d.size() == 4 && d.bucketCount() == 7, "Reinsert 17");
}

void testEmptyDirectory()
{
    RoomDictionary d;
    check(d.size() == 0, "New directory is empty");
    check(!d.find(99).has_value() && d.size() == 0, "Empty lookup");
    check(!d.erase(99) && d.size() == 0, "Empty deletion");
}

void testThreeBuckets()
{
    RoomDictionary d(3);
    check(d.bucketCount() == 3, "Custom capacity 3");
    check(d.put(2, "Office") && d.put(5, "Lab") && d.put(8, "Gym")
        && d.size() == 3, "Three colliding keys");
    check(d.erase(5) && !d.find(5).has_value() && d.size() == 2,
        "Delete middle key 5");
    check(d.find(2) == "Office" && d.find(8) == "Gym"
        && d.bucketCount() == 3, "Neighbors survive; capacity stays fixed");
}

void testZeroAndEmptyValue()
{
    RoomDictionary d;
    check(d.put(0, "Entrance") && d.find(0) == "Entrance", "Key zero");
    check(d.put(7, "") && d.size() == 2, "Insert empty string");
    const auto value = d.find(7);
    check(value.has_value() && value->empty() && !d.find(14).has_value(),
        "Empty value differs from missing key");
}

void testSingleBucketAndIndependentObjects()
{
    // Prediction: all keys collide; updating one object leaves the other
    // unchanged. Deleting key 4 leaves key 9 in the first object.
    RoomDictionary first(1);
    RoomDictionary second(1);
    check(first.put(4, "Art") && first.put(9, "Music")
        && second.put(4, "Science"), "Single-bucket insertions");
    check(!first.put(4, "Drama") && first.find(4) == "Drama"
        && second.find(4) == "Science" && first.size() == 2
        && second.size() == 1, "Independent objects and repeated key");
    check(first.erase(4) && first.find(9) == "Music"
        && !first.find(4).has_value() && second.find(4) == "Science"
        && first.size() == 1 && second.size() == 1
        && first.bucketCount() == 1, "Single-bucket deletion preserves neighbor");
}

int main()
{
    testClassroomSequence();
    testEmptyDirectory();
    testThreeBuckets();
    testZeroAndEmptyValue();
    testSingleBucketAndIndependentObjects();
    std::cout << "All student tests passed.\n";
    return EXIT_SUCCESS;
}
