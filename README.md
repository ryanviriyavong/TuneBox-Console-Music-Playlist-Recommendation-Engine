# TuneBox: Console Music Playlist & Recommendation Engine

## Problem Statement
Casual music listeners managing local audio libraries lack a fast, lightweight terminal tool to search tracks instantly, manage custom playlists and an upcoming playback queue, browse music by genre and artist hierarchy, and discover similar songs without heavy streaming interfaces. TuneBox provides a keyboard-driven C++17 command-line media library, playback queue, and track recommender.

## Build & Run Instructions (Visual Studio, C++17)
1. Open the solution (`TuneBox.sln`) in Visual Studio.
2. Open **Project Properties** -> **Configuration Properties** -> **C/C++** -> **Language** and set **C++ Language Standard** to **ISO C++17 Standard (`/std:c++17`)** across all configurations and platforms.
3. Build the solution using **Ctrl + Shift + B** (`Build` -> `Build Solution`).
4. Run without debugging using **Ctrl + F5** (`Debug` -> `Start Without Debugging`).

## Planned CS 210 Data Structures
- **Hash Table (`CatalogDirectory`)**: Maps song titles to `Song` records using `std::unordered_map` for O(1) average-case lookup, search, and duplicate prevention.
- **Linked List (`Playlist`)**: Stores an ordered sequence of user-selected tracks using a custom singly linked list with O(1) tail insertion and O(N) search/removal by title.
- **Queue / FIFO (`PlaybackQueue`)**: Manages upcoming tracks in first-in, first-out order with O(1) enqueue and play-next dequeue operations.
- **Tree (`CatalogTree`)**: Organizes the catalog hierarchically by `Genre -> Artist -> Song` using ordered `std::map` keys with O(N) traversal to print categorized and sorted listings.
- **Graph / Adjacency List (`SimilarityGraph`)**: Connects tracks sharing an artist or genre via undirected edges and runs O(V + E) breadth-first search (BFS) to recommend similar tracks.

## Current Scaffold Status (Final Project 1)
Includes a compiling C++17 Visual Studio scaffold (`Tunebox.cpp`) implementing all five core data structures, starter catalog loading, and an end-to-end execution path verifying catalog search, playlist management, FIFO queue playback, hierarchical catalog tree output, and BFS track recommendations.
