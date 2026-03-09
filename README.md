

# Overview

In this lab, I implemented a hash table from scratch in C++. The goal was to understand how hash tables actually work instead of relying on built-in data structures like `std::unordered_map`. The hash table stores string keys with integer values. Collisions are handled using separate chaining, which means each bucket can hold multiple elements using a list.


# Part 1 — Class Structure

The hash table uses a vector of lists to store the data. Each position in the vector represents a bucket, and each bucket contains a list of key-value pairs. When two keys hash to the same index, they are stored in the same bucket list instead of overwriting each other. The class also keeps track of the number of elements stored, the capacity of the table, and the number of collisions that occur during insertion.


# Part 2 — Hash Function

The hash function used in this implementation is a polynomial rolling hash. It processes each character in the string and builds a numeric hash value by multiplying the current hash by a prime number and adding the ASCII value of the character. The final hash value is then reduced using modulo with the table capacity to determine the bucket index. Using a prime number helps distribute the keys more evenly across the table.


# Part 3 — Insert and Collision Handling

When inserting a new key-value pair, the hash function determines which bucket the key belongs to. If the bucket is empty, the element is inserted directly. If the bucket already contains elements, a collision occurs and the new element is added to the list in that bucket. If the key already exists in the table, the value is updated instead of inserting a duplicate entry.


# Part 4 — Resizing (Rehashing)

To keep the hash table efficient, resizing is triggered when the load factor becomes greater than 0.75. At that point, the capacity of the table is doubled and a new table is created. All existing elements are then reinserted into the new table using the updated capacity. This process, called rehashing, helps reduce collisions and improves performance when the table grows larger.


# Part 5 — Testing Program

In the testing program, more than 100 keys were inserted into the hash table. After inserting the data, the program prints the table capacity, number of stored elements, load factor, and total number of collisions. The program also tests searching for keys that exist in the table and keys that do not exist. In addition, several keys are removed to confirm that the remove operation works correctly.


# Part 6 — Experimental Analysis

Three different types of input data were tested to observe how the hash table performs.

Random strings generally produced the best distribution across the table. Since the characters are unpredictable, the hash function spreads the keys across many buckets and results in fewer collisions.

Sequential keys such as "student1", "student2", and "student3" produced slightly more collisions. Because the keys follow a pattern, some of them ended up hashing to similar locations.

Keys with the same prefix such as "data_0001", "data_0002", and "data_0003" created the most collisions. Since the beginning of the strings is identical, the hash values are more similar before the final characters are processed.

Overall, the experiment showed how the pattern of the input data can affect how evenly the keys are distributed in the hash table.
