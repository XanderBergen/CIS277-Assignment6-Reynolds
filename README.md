# Assignment 6: Dictionary ADT and Hashing

## Student

- Name: Alexander Reynolds
- Course: CIS-277-B010.2026FA

## Design

Initial Plan: I will implement the dictionary using a hash table with 7 buckets. Each bucket will contain a vector of key-value pairs, where the key in an unsigned room ID and the value is the location name. To choose which bucket a key belongs in, i will use key mod the number of buckets. If 2 values map to the same bucket, both will be stored in that bucket's vector. To find a key, I will loop through the buckets, and compare each key with the requested key. If a key already exists, I will replace its value without inserting another entry. To erase an entry, I will find the matching key and only remove that pair, leaving other entries intact. The count will increase when inserting a new key, and decrease when deleting a key. Updating an existing key will not change the count. 

Bucket Predictions:

Predicted Table After Inserting (10, Library), (17, Tutoring), (11, Cafeteria), (24, Computer Lab):\
Bucket 0: Empty\
Bucket 1: Empty\
Bucket 2: Empty\
Bucket 3: (10, Library) -> (17, Tutoring) -> (24, Computer Lab)\
Bucket 4: (11, Cafeteria)\
Bucket 5: Empty\
Bucket 6: Empty\

Predicted Table After Updating Key 17 to Math Center:\
Bucket 0: Empty\
Bucket 1: Empty\
Bucket 2: Empty\
Bucket 3: (10, Library) -> (17, Math Center) -> (24, Computer Lab)\
Bucket 4: (11, Cafeteria)\
Bucket 5: Empty\
Bucket 6: Empty\

Predicted Table After Deleting Key 17:\
Bucket 0: Empty\
Bucket 1: Empty\
Bucket 2: Empty\
Bucket 3: (10, Library) -> (24, Computer Lab)\
Bucket 4: (11, Cafeteria)\
Bucket 5: Empty\
Bucket 6: Empty\
