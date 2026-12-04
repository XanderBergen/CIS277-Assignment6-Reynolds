# Assignment 6: Dictionary ADT and Hashing

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Design

Initial Plan: I will implement the dictionary using a hash table with 7 buckets. Each bucket will contain a vector of key-value pairs, where the key is an unsigned room ID and the value is the location name. To choose which bucket a key belongs in, I will use key mod the number of buckets. If 2 values map to the same bucket, both will be stored in that bucket's vector. To find a key, I will loop through the buckets, and compare each key with the requested key. If a key already exists, I will replace its value without inserting another entry. To erase an entry, I will find the matching key and only remove that pair, leaving other entries intact. The count will increase when inserting a new key, and decrease when deleting a key. Updating an existing key will not change the count. 

Bucket Predictions:

Predicted Table After Inserting (10, Library), (17, Tutoring), (11, Cafeteria), (24, Computer Lab):\
Bucket 0: Empty\
Bucket 1: Empty\
Bucket 2: Empty\
Bucket 3: (10, Library) -> (17, Tutoring) -> (24, Computer Lab)\
Bucket 4: (11, Cafeteria)\
Bucket 5: Empty\
Bucket 6: Empty

Predicted Table After Updating Key 17 to Math Center:\
Bucket 0: Empty\
Bucket 1: Empty\
Bucket 2: Empty\
Bucket 3: (10, Library) -> (17, Math Center) -> (24, Computer Lab)\
Bucket 4: (11, Cafeteria)\
Bucket 5: Empty\
Bucket 6: Empty

Predicted Table After Deleting Key 17:\
Bucket 0: Empty\
Bucket 1: Empty\
Bucket 2: Empty\
Bucket 3: (10, Library) -> (24, Computer Lab)\
Bucket 4: (11, Cafeteria)\
Bucket 5: Empty\
Bucket 6: Empty

Changes to Initial Plan: Instead of looping through all buckets when searching for a key, I used the supplied indexFor() helper function to calculate the key's bucket index, allowing me to search only the selected bucket, making the search more efficient. Rather than using 7 buckets, the constructor allows any positive number of buckets, with 7 as the default. I implemented a separate entry counter so that size() can return the number of stored entries in O(1) time without counting the entries in each bucket. None of my code was reused from previous projects, but I did use the supplied files from the preflight zip.

## How to Compile

This program requires a compiler that supports C++23. Open a terminal in the root directory of the repository.

To compile the room directory program:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp RoomDictionary.cpp -o room_directory
```

To compile the student tests:

```bash
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp RoomDictionary.cpp -o student_tests
```

## How to Run

After compiling the programs, use the following commands to run them.

### Windows PowerShell

```powershell
.\room_directory.exe
.\student_tests.exe
```

### Linux/macOS

```bash
./room_directory
./student_tests
```

## Tests and Results

### Classroom Sequence

| Test Input | Expected Result | Actual Result | Status |
|---|---|---|---|
| Create default dictionary | Size 0, 7 buckets | Size 0, 7 buckets | PASS |
| Insert (10, Library) | true, size 1 | true, size 1 | PASS |
| Insert (17, Tutoring) | true, size 2 | true, size 2 | PASS |
| Insert (11, Cafeteria) | true, size 3 | true, size 3 | PASS |
| Insert (24, Computer Lab) | true, size 4 | true, size 4 | PASS |
| Find 17 | Tutoring, size 4 | Tutoring, size 4 | PASS |
| Find 31 | No value, size 4 | No value, size 4 | PASS |
| Put (17, Math Center) | false, Math Center, size 4 | false, Math Center, size 4 | PASS |
| Erase 17 | true, key absent, size 3 | true, No Value, size 3 | PASS |
| Find 10, 24, and 11 | Library, Computer Lab, and Cafeteria, size 3 | Library, Computer Lab, Cafeteria, size 3 | PASS |
| Erase 17 again | false, size 3 | false, size 3 | PASS |
| Put (17, Advising) | true, Advising, size 4, 7 buckets | true, Advising, size 4, 7 buckets | PASS |

### Changed-Input Tests

| Test Input | Expected Result | Actual Result | Status |
|---|---|---|---|
| Create empty dictionary | Size 0 | size 0 | PASS |
| Find 99 in empty dictionary | No value, size 0 | No value, size 0 | PASS |
| Erase 99 in empty dictionary | false, size 0 | false, size 0 | PASS |
| Create dictionary with 3 buckets | Bucket count 3 | 3 buckets | PASS |
| Insert (2, Office), (5, Lab), (8, Gym) | All insertions succeed, size 3 | true, true, true (all insertions succeed), size 3 | PASS |
| Erase 5 | true, key absent, size 2 | true, no value, size 2 | PASS |
| Find 2 and 8 | Office and Gym, 3 buckets | Office, Gym, 3 buckets | PASS |
| Insert (0, Entrance) | true, Entrance | true, Entrance | PASS |
| Insert (7, "") | true, size 2 | true, size 2 | PASS |
| Find 7 and 14 | Empty string for 7, no value for 14 | Empty string, no value | PASS |

### Additional Changed-Input Case

Prediction: As both dictionaries contain only 1 bucket, all keys will map to bucket 0. Updating or deleting entries from the first dictionary will not affect the second. Deleting an entry will preserve the remaining colliding entries.

| Test Input | Expected Result | Actual Result | Status |
|---|---|---|---|
| Insert (4, Art) and (9, Music) into the first dictionary, and (4, Science) into the second | All insertions succeed | true, true, true (all insertions succeed) | PASS |
| Update key 4 to Drama in the first dictionary | false, first value Drama, second value Science, sizes 2 and 1 | false, first: "Drama", size 2; second: "Science", size 1 | PASS |
| Erase key 4 from the first dictionary |  true, first key 4: No value, key 9: "Music", size 1, buckets 1; second key 4: "Science", size 1 | true, first key 4: No value, key 9: "Music", size 1, buckets 1; second key 4: "Science", size 1 | PASS |

### Final Test Results

| Test | Actual Result | Status |
|---|---|---|
| Compilation | main.cpp and student_tests.cpp passed | PASS |
| Console demonstration | All outputs match the expected results | PASS |
| Student tests | 25/25 checks passed | PASS |
| Public tests | 94/94 checks passed | PASS |
| Public validator | 94/94 checks passed | PASS |

## Analysis Questions

1. The keys 10, 17, and 24 collide because 10 % 7 = 3, 17 % 7 = 3, and 24 % 7 = 3, while key 11 does not collide because 11 % 7 = 4. This is different from inserting key 17 twice as that would replace the existing entry for key 17, instead of creating a new entry like with colliding keys.
2. Deleting key 17 preserves keys 10 and 24 because the erase() function searches the selected bucket and uses bucket.erase(it) to remove only the matching key-value pair, leaving the other entries unaffected.
3. After inserting the keys 10, 17, 11, and 24 in that order using linear probing, slots 0-6 contain [Empty, Empty, Empty, 10, 17, 11, 24]. After deleting key 17, slot 4 contains a tombstone. Searching for key 24 checks slots 3, 4, 5, and 6. The search continues past the tombstone because another entry may have been placed farther along during a collision, which is true in this case.
4. The load factor after 4 insertions is 4/7, or ~0.571. With a well-distributed hash function and controlled load factor, put(), find(), and erase() all have an expected time complexity of O(1). In the case where all keys collide, it has O(n) time complexity. Due to the fixed bucket count, performance decreases the more entries are added. size() and bucketCount() have a complexity of O(1). The table's space complexity is O(n + m), where n is the number of entries, and m is the number of buckets.

## AI Use

I used ChatGPT to generate main.cpp, student_tests.cpp, and RoomDictionary.cpp. Originally student_tests.cpp was only outputting pass or fail, without providing any data about the actual results of the test. I revised this so it would provide useful information for my Tests and Results section. I verified the programs by compiling them with MSYS2 UCRT64 locally and running student_tests.cpp, public_tests.cpp, main.cpp, validate.py to verify the results. I chose to only search the selected bucket when finding, deleting, or updating entries. The 3 bucket collision test confirmed that deleting a key preserved the other entries within the bucket. During this assignment I learned how separate chaining handles collisions, how repeated keys differ from collisions, and how a fixed bucket count affects hash table performance as more entries are added.
