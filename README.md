# Songify – Music Library Management Engine (C++)

A C++ back-end component for a music-streaming application. It manages users, a global song catalogue, and each user's personal library with ratings and play counts. All data structures, searching, and sorting are written from scratch, with no STL containers.

> Developed for **INFO-3135 Data Structures & Algorithms** (Fall 2026), Fanshawe College.

---

## Overview

Songify is designed as a drop-in module for a larger existing application. The public API (`cSongify`, `cPerson`, `cSong`) was fixed by the project specification. My job was to build the internal architecture and implementation behind that interface. Under that constraint, the API couldn't change, and the module had to compile, link, and run reliably when inserted into a 64-bit Win32 console application in both Debug and Release builds.

The main design requirement is **data consistency**. When a song's details change, or the song is deleted from the catalogue, every user's library reflects the change immediately.

## Key Features

- **User management:** add, update, delete, and look up users by Songify ID or Social Insurance Number (SIN), with duplicate-ID protection and dual-key (ID + SIN) verification on updates.
- **Global song catalogue:** add, update, delete, and search songs by unique ID or by title and artist. Duplicate songs are ignored.
- **Personal libraries:** each user has a library that stores their own **rating (0–5)** and **play count** for each song.
- **System-wide consistency:** library entries store a song ID rather than a copy of the song, so catalogue edits show up across all users automatically. Deleting a song removes it from every user's library.
- **Sorted retrieval:**
  - Users sorted by last name, then first name (ascending or descending)
  - Users sorted by Songify ID
  - A user's library sorted by rating or by number of plays
- **Safe memory handling:** results are returned as caller-owned copies, allocation failures are checked (`std::nothrow`), and all nodes are released in the destructor.

## Architecture

| Component | Structure | Purpose |
|---|---|---|
| User registry | Doubly linked list (`sUserNode`) | O(1) insertion at the tail and safe removal from any position |
| Song library (per user) | Doubly linked list (`sSongLibraryNode`) | Stores song ID, rating, and play count for each user |
| Global catalogue | Custom dynamic array (`cSongArray`) | Single source of truth for song data. Grows by doubling, with overflow checks |
| Sorting | Selection sort | Hand-written ordering for users and libraries |

## Technologies

- C++20
- Visual Studio (MSVC v145), Win32 x64
- No STL containers or third-party libraries (per project rules)

## Project Structure

```
Songify_F25_StarterCode/
├── cSongify.h / cSongify_EMPTY_IMPLEMENTATION.cpp   # Core engine (my implementation)
├── cSongArray.h / cSongArray.cpp                    # Custom dynamic array (mine)
├── cPerson.h / cSong.h                              # API data types (provided)
├── cPersonGenerator.h / cMusicGenerator.h           # Test-data generators (provided)
├── helperFunctions.*, cLogger.*                     # Utilities (provided)
├── SongifyTestCode_Example.cpp, theMain.cpp         # Example test harness (provided)
└── Data/                                            # Public datasets used for test data
```

## Getting Started

1. Open `Songify_F25_StarterCode.sln` in Visual Studio.
2. Select the **x64** platform (Debug or Release).
3. Build and run. `theMain.cpp` runs the example test harness against the Songify engine.

The optional data-generation library builds realistic test users and songs from U.S. Census name data and the Billboard Hot 100 dataset in the `Data/` folder.

## Skills Demonstrated

- Designing and implementing linked lists and dynamic arrays from first principles
- Manual memory management and leak-free cleanup in C++
- Implementing searching and sorting algorithms without library support
- Working within a fixed API contract, as when integrating into an existing codebase
- Defensive programming: input validation, error reporting, and allocation-failure handling

## Acknowledgements

This project was completed as a course assignment. The **starter code was provided by Professor Michael Feeney**. That includes the public API class definitions (`cSongify`, `cPerson`, `cSong`), the person and music data generators, the logger, the helper functions, and the example test harness.

**My contributions:** the internal design of `cSongify` (linked-list user and library structures), the full implementation of every `cSongify` method, and the custom `cSongArray` dynamic array.

Datasets: U.S. Social Security baby-name data, the 2010 U.S. Census surname data, San Francisco street names (Data.gov), and the Billboard Hot 100 dataset (data.world, kcmillersean).

## Author

**Arian Rrafshi**
