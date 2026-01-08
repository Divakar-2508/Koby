# Koby

Koby is a lightweight, modern C++ web server **library** with JSON support, made with no external dependencies.
Works on C++ 23.
**Note** - This project was/is made for learning purpose..

## Example

```cpp
#include "koby.h"
#include <iostream>

int main() {
    Koby::Server my_server(8088);

    my_server.get("/", [](Koby::Request &req) -> Koby::Response {
        std::cout << "Got an " << req.path << "\n";
        return Koby::Response(200, "Hello from Koby!");
    });

    my_server.get("/html", [](Koby::Request &req) -> Koby::Response {
        return Koby::Response::load_html("some.html");
    });

    my_server.post("/json", [](Koby::Request &req) -> Koby::Response {
        Koby::Json json = {
            {"name", "morbius"},
            {"IsMarried", false},
            {"Body Count", 20000},
            {"Height", 6.12},
            {"Hobbies", Koby::Json{{"morning", {"waking", "sleeping"}}, {"evening", {"Eating", "killing"}}}}
        };
        return Koby::Response::json(json);
    });

    std::cout << "Koby is running at http://localhost:" << my_server.port << std::endl;
    my_server.run();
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

