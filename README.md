# Highway Route Planner

This repository contains a C implementation of a route planning system developed for the final project of the Algorithms and Data Structures course.

The program simulates the management of service stations along a highway and provides tools to dynamically modify the infrastructure and compute optimal travel routes between stations. Each service station is identified by its distance from the start of the highway and maintains a set of electric vehicles, each characterized by its driving range (autonomy).

The main objective of the system is to determine a feasible route between two stations using the **minimum number of stops**, considering that at each stop the traveler must switch to one of the electric vehicles available at that station.

The program supports dynamic updates to the highway configuration through a set of commands read from standard input, including:

- adding or removing service stations  
- adding or removing vehicles from a station  
- planning the optimal route between two stations  

When a route exists, the program outputs the sequence of stations that compose the path, including both the starting and destination stations. If multiple optimal routes exist with the same number of stops, the algorithm selects the one that prioritizes stations with **smaller distances from the start of the highway** in the final part of the route.

The implementation focuses on algorithmic efficiency and careful management of dynamic data structures, as the evaluation of the project is based on automated tests that measure correctness, execution time, and memory usage.

## Technical constraints

- Language: **C (C11 standard)**
- Only the **standard C library** is allowed
- No multithreading
- Input is read from **stdin** and output is written to **stdout**.
