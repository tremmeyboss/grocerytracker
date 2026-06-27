# Corner Grocer Item Tracker

C++ item-frequency tracker that reads grocery transaction data, calculates purchase counts using STL maps, and outputs results as a text histogram and backed data file.

## Project Summary
This program was designed to solve an inventory analysis problem for a fictional grocery store. The Corner Grocer needed a way to analyze purchase records and determine how frequently each item was purchased throughout the day. The program reads from an input file of item transactions, calculates purchase frequency using a C++ map, and outputs the data in multiple formats — including a text-based histogram and a backed frequency file — allowing store managers to make informed decisions about produce floor layout.

## What I Did Particularly Well
I feel I handled the data structure selection well. Using a `std::map` to store and accumulate item frequencies was efficient and kept the logic clean. I also wrote clear, modular functions that separated concerns — input handling, frequency calculation, display, and file output were each kept distinct, which made the program easy to follow and test.

## Where I Could Enhance the Code
The input parsing could be made more robust — currently it assumes well-formed data. Adding error handling for malformed lines, duplicate casing (e.g. "apple" vs "Apple"), or missing files would make it more production-ready. I could also improve efficiency at scale by moving to an `unordered_map` for O(1) average lookups instead of O(log n).

## Most Challenging Aspects
The most challenging part was managing the interaction between the C++ frontend and the Python script for frequency file generation, and ensuring the output file was written and read back correctly. I worked through this by isolating each component and testing them independently before integrating them together.

## Transferable Skills
File I/O, STL container usage (particularly maps), and modular program design are all highly transferable. These patterns appear constantly in larger software systems, and understanding how to structure a program around data flow is something I'll carry into every future project.

## Maintainability, Readability, and Adaptability
I used clear variable and function names, inline comments explaining non-obvious logic, and a menu-driven interface that makes extending functionality straightforward. Adding a new menu option or output format would require minimal changes to the existing structure.
