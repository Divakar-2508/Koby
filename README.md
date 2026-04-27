# Koby

Koby is a lightweight, modern C++ web server framework with JSON support, inspired by Express.js and built using Asio. It enables you to rapidly create REST APIs and web applications in C++ with a clean, expressive syntax.

## Caution
It's a Toy project BTW
⚠️ Work in Progess

## Features

- Simple API for defining routes (`GET`, `POST`, etc.)
- JSON parsing and response utilities
- Easy to get started

## Example

```cpp
#include "koby.h"
#include <iostream>
#include <stdexcept>

Koby::Response index_route(Koby::Request &req) {
    return Koby::Response::load_html("some.html");
}

int main() {
    try {
        Koby::Server my_server(8088);

        my_server.get("/", [](Koby::Request &req) -> Koby::Response {
            return Koby::Response::json(Koby::Json{{"name", "something"},
                                                   {"two", "three"},
                                                   {"Age", 3},
                                                   {"Marks", {12, 34, 12}}});
        });

        my_server.get("/home", [](Koby::Request &req) -> Koby::Response {
            return Koby::Response::text("Hello World!");
        });

        my_server.get("/some", index_route);

        my_server.run();
    } catch (std::runtime_error e) {
        std::cerr << e.what();
    }
}
```

## Getting Started

### Prerequisites

- C++23 Compatible Compiler.
- CMake 4.0+

### Building

1. Clone the repository:

   ```bash
   git clone https://github.com/Divakar-2508/Koby.git
   cd Koby
   ```

2. Build with CMake:

   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

### Running

```bash
./Koby
```
The server will start on `localhost:8088` by default (customize the port as needed).

## Project Structure

```
include/         # Public headers (API)
src/             # Source code
    main.cpp     # Example server
    server.cpp   # Server implementation
    request.cpp  # HTTP request parsing
    response.cpp # HTTP responses
    util.cpp     # Utilities (e.g., headers, methods, 404 page)
    json.cpp     # JSON handling
CMakeLists.txt   # Build configuration
```

---

