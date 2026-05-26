# Multithreaded Console Chat (C++20 & Winsock2)

A lightweight, efficient, and fully autonomous client-server console chat application developed in modern **C++20** using the **Winsock2** API for Windows networking.

## Key Features & Technologies
* **Multithreading (`std::thread`):** Features a multi-threaded architecture. The server processes multiple clients simultaneously without blocking, while the client handles user input and background network listening in parallel.
* **Modern C++20:** Built in **Visual Studio** using modern C++ standards and idioms.
* **Full UTF-8 Support (Cyrillic):** Ensures flawless rendering of Russian characters in the Windows console through explicit configuration of code page `65001` and the `/utf-8` compiler option.
* **Memory Safety:** Implementation of explicit buffer clearing using `memset()` before every network read preventing data overlapping or leakage from previous chat sessions.
* **100% Autonomous:** Operates completely offline over the local loopback address (`127.0.0.1`) or within an isolated Local Area Network (LAN) without internet access.

## Network Architecture
1. **Server:** Functions as a centralized packet relay. It initializes Winsock, binds to port `8080`, and enters a listening state. Upon handling incoming connections via `accept()`, it reads nicknames and spawns dedicated worker threads to route raw message streams between clients.
2. **Client:** Establishes a remote connection via `connect()`. Prompts the user for a unique nickname on startup. It is decoupled into two threads: the main execution thread captures user input via `std::getline()`, and a detached background thread handles asynchronous packet reception with `recv()`.

## Build and Run Instructions
1. Clone the repository to your local machine.
2. Open the server and client projects in Visual Studio.
3. **Mandatory Configuration:** Navigate to *Project Properties -> C/C++ -> Command Line* and add the `/utf-8` flag in the "Additional Options" field for both projects.
4. Build the solution in `Debug` or `Release` configuration.
5. Execute **Server.exe** first.
6. Launch two separate instances of **Client.exe** to simulate two distinct chat participants.
7. Enter your nicknames and begin messaging. Type `exit` to disconnect safely.
