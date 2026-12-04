#include "RoomDictionary.h"
#include <cstdlib>
#include <iostream>
#include <optional>
#include <string>

// Report observed values as well as whether they match the prediction.
int passed = 0;
int total = 0;

std::string boolean(bool value)
{
    return value ? "true" : "false";
}

std::string found(const std::optional<std::string>& value)
{
    return value ? "\"" + *value + "\"" : "No value";
}

std::string sizeOf(const RoomDictionary& d)
{
    return ", size " + std::to_string(d.size());
}

std::string capacityOf(const RoomDictionary& d)
{
    return ", buckets " + std::to_string(d.bucketCount());
}

void check(const std::string& input, const std::string& expected,
    const std::string& actual)
{
    ++total;
    const bool matches = expected == actual;
    if (matches)
        ++passed;

    std::cout << "Input:    " << input << '\n'
        << "Expected: " << expected << '\n'
        << "Actual:   " << actual << '\n'
        << "Status:   " << (matches ? "PASS" : "FAIL") << "\n\n";
}

void testClassroomSequence()
{
    std::cout << "=== Classroom Sequence ===\n\n";
    RoomDictionary d;
    check("Create default dictionary", "size 0, buckets 7",
        "size " + std::to_string(d.size()) + capacityOf(d));

    bool result = d.put(10, "Library");
    check("Insert (10, Library)", "true, size 1", boolean(result) + sizeOf(d));
    result = d.put(17, "Tutoring");
    check("Insert (17, Tutoring)", "true, size 2", boolean(result) + sizeOf(d));
    result = d.put(11, "Cafeteria");
    check("Insert (11, Cafeteria)", "true, size 3", boolean(result) + sizeOf(d));
    result = d.put(24, "Computer Lab");
    check("Insert (24, Computer Lab)", "true, size 4", boolean(result) + sizeOf(d));

    check("Find 17", "\"Tutoring\", size 4", found(d.find(17)) + sizeOf(d));
    check("Find 31", "No value, size 4", found(d.find(31)) + sizeOf(d));

    result = d.put(17, "Math Center");
    check("Put (17, Math Center)", "false, \"Math Center\", size 4",
        boolean(result) + ", " + found(d.find(17)) + sizeOf(d));
    result = d.erase(17);
    check("Erase 17", "true, No value, size 3",
        boolean(result) + ", " + found(d.find(17)) + sizeOf(d));
    check("Find 10, 24, and 11", "\"Library\", \"Computer Lab\", \"Cafeteria\", size 3",
        found(d.find(10)) + ", " + found(d.find(24)) + ", " +
        found(d.find(11)) + sizeOf(d));
    result = d.erase(17);
    check("Erase 17 again", "false, size 3", boolean(result) + sizeOf(d));
    result = d.put(17, "Advising");
    check("Put (17, Advising)", "true, \"Advising\", size 4, buckets 7",
        boolean(result) + ", " + found(d.find(17)) + sizeOf(d) + capacityOf(d));
}

void testEmptyDirectory()
{
    std::cout << "=== Empty Directory ===\n\n";
    RoomDictionary d;
    check("Create empty dictionary", "size 0", "size " + std::to_string(d.size()));
    check("Find 99 in empty dictionary", "No value, size 0", found(d.find(99)) + sizeOf(d));
    const bool result = d.erase(99);
    check("Erase 99 in empty dictionary", "false, size 0", boolean(result) + sizeOf(d));
}

void testThreeBuckets()
{
    std::cout << "=== Three Buckets ===\n\n";
    RoomDictionary d(3);
    check("Create dictionary with 3 buckets", "buckets 3",
        "buckets " + std::to_string(d.bucketCount()));
    const bool a = d.put(2, "Office");
    const bool b = d.put(5, "Lab");
    const bool c = d.put(8, "Gym");
    check("Insert (2, Office), (5, Lab), (8, Gym)", "true, true, true, size 3",
        boolean(a) + ", " + boolean(b) + ", " + boolean(c) + sizeOf(d));
    const bool result = d.erase(5);
    check("Erase 5", "true, No value, size 2",
        boolean(result) + ", " + found(d.find(5)) + sizeOf(d));
    check("Find 2 and 8", "\"Office\", \"Gym\", buckets 3",
        found(d.find(2)) + ", " + found(d.find(8)) + capacityOf(d));
}

void testZeroAndEmptyValue()
{
    std::cout << "=== Key Zero and Empty String ===\n\n";
    RoomDictionary d;
    bool result = d.put(0, "Entrance");
    check("Insert (0, Entrance)", "true, \"Entrance\"",
        boolean(result) + ", " + found(d.find(0)));
    result = d.put(7, "");
    check("Insert (7, empty string)", "true, size 2", boolean(result) + sizeOf(d));
    check("Find 7 and 14", "\"\", No value", found(d.find(7)) + ", " + found(d.find(14)));
}

void testSingleBucketAndIndependentObjects()
{
    // Prediction: all keys collide; updating one object leaves the other
    // unchanged. Deleting key 4 leaves key 9 in the first object.
    std::cout << "=== Single Bucket and Independent Objects ===\n\n";
    RoomDictionary first(1);
    RoomDictionary second(1);
    const bool a = first.put(4, "Art");
    const bool b = first.put(9, "Music");
    const bool c = second.put(4, "Science");
    check("Insert (4, Art), (9, Music) in first; (4, Science) in second",
        "true, true, true", boolean(a) + ", " + boolean(b) + ", " + boolean(c));
    bool result = first.put(4, "Drama");
    check("Update key 4 to Drama in first dictionary",
        "false, first: \"Drama\", size 2; second: \"Science\", size 1",
        boolean(result) + ", first: " + found(first.find(4)) + sizeOf(first) +
        "; second: " + found(second.find(4)) + sizeOf(second));
    result = first.erase(4);
    check("Erase key 4 from first dictionary",
        "true, first key 4: No value, key 9: \"Music\", size 1, buckets 1; second key 4: \"Science\", size 1",
        boolean(result) + ", first key 4: " + found(first.find(4)) +
        ", key 9: " + found(first.find(9)) + sizeOf(first) + capacityOf(first) +
        "; second key 4: " + found(second.find(4)) + sizeOf(second));
}

int main()
{
    testClassroomSequence();
    testEmptyDirectory();
    testThreeBuckets();
    testZeroAndEmptyValue();
    testSingleBucketAndIndependentObjects();
    std::cout << passed << '/' << total << " student checks passed.\n";
    return passed == total ? EXIT_SUCCESS : EXIT_FAILURE;
}
