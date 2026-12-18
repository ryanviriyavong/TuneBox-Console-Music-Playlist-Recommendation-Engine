TuneBox: Console Music Playlist & Recommendation Engine

Problem Statement
Casual music listeners managing local audio libraries lack a fast, lightweight terminal tool to search tracks instantly, manage custom playlists and an upcoming playback queue, browse music by genre and artist hierarchy, and discover similar songs without heavy streaming interfaces. TuneBox provides a C++17 command-line media library, playback queue, and track recommender.

Project Features
TuneBox supports exact-title catalog search with duplicate prevention when loading songs. It provides ordered playlist management for appending tracks to a named playlist (such as "Study Session"), removing tracks by title, and listing current tracks. Upcoming playback is handled by a FIFO queue that supports enqueueing and dequeuing the next track. Users can browse the catalog hierarchically by Genre, Artist, and Song with formatted M:SS durations, and discover related tracks through breadth-first search (BFS) recommendations over songs sharing an artist or genre. The current scaffold includes an end-to-end verification in main() that loads five starter songs (Blinding Lights, Save Your Tears, Midnight City, Sunflower, and Circles) and exercises search, playlist insertion, queueing, playback, tree printing, and recommendations.

Data Structures Used
CatalogDirectory uses a hash table backed by std::unordered_map<std::string, Song> to map song titles to Song records with O(1) average-case lookup and duplicate prevention, and O(N) retrieval for allSongs().

Playlist uses a custom singly linked list (Node chain with head, tail, and count tracking) to store an ordered sequence of user-selected tracks with O(1) tail append and O(N) search and removal by title. Copy and assignment are deleted, and the destructor frees all nodes.

PlaybackQueue uses a FIFO queue backed by std::queue to manage upcoming tracks in first-in, first-out order with O(1) enqueue and playNext() dequeue operations.

CatalogTree uses an ordered tree backed by std::map<std::string, std::map<std::string, std::vector>> to organize the catalog hierarchically by Genre -> Artist -> Song, with O(N) traversal to print categorized and sorted listings.

SimilarityGraph uses a graph adjacency list backed by std::unordered_map<std::string, std::vectorstd::string> to connect tracks sharing an artist or genre via undirected edges, running O(V + E) breadth-first search (BFS) in recommendSimilar() to suggest up to maxRecs related tracks.

Build Instructions
To build in Visual Studio (C++17), open the solution (TuneBox.sln) in Visual Studio, go to Project Properties -> Configuration Properties -> C/C++ -> Language, set C++ Language Standard to ISO C++17 Standard (/std:c++17) across all configurations and platforms, and build the solution using Ctrl + Shift + B (Build -> Build Solution).

Optionally, you can compile from the command line. With MSVC (cl), run: cl /std:c++17 /EHsc Tunebox.cpp /Fe:TuneBox.exe. With g++ or clang++, run: g++ -std=c++17 -O2 -Wall -Wextra Tunebox.cpp -o TuneBox.

Usage Instructions
Run the program without debugging in Visual Studio using Ctrl + F5 (Debug -> Start Without Debugging), or execute ./TuneBox (or TuneBox.exe) from a terminal. Review the console output from main() to verify catalog search, playlist count, queue size before and after playNextTrack(), the CatalogTree hierarchy, and BFS recommendations for "Blinding Lights". To customize behavior in the current scaffold, edit starterSongs or the TuneBoxEngine calls (loadStarterCatalog, searchSong, addToPlaylist, queueSong, playNextTrack, printCatalogTree, and getRecommendations) in Tunebox.cpp and rebuild.
