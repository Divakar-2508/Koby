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
