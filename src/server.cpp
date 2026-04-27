#include <asio.hpp>
#include <asio/write.hpp>
#include <string>
#include <unordered_map>

#include "koby.h"
#include "tcp.h"

namespace Koby {

Server::Server(int port) : port(port) {}

void Server::run() {
    bz::TcpListener listener(port);

    for (;;) {
        bz::TcpSocket socket = listener.accept();
        std::string request;
        char buffer[1024];

        for (;;) {
            int rlen = socket.read(buffer, 1024);
            if (rlen == 0) {
                std::string response = "Invalid Request Format";
                socket.write(response.c_str(), response.length());
                socket.close();
                break;
            }

            request.append(buffer, rlen);

            if (request.contains("\r\n\r\n")) {
                break;
            }
        }

        Request req(request);
        std::string response;

        if (route_map.contains(req.path)) {
            std::unordered_map<Method, RouteHandler> &handlers =
                route_map[req.path];

            if (!handlers.contains(req.method)) {
                response = "Method not supported";
            } else {
                RouteHandler &handler = handlers[req.method];
                Response resp = handler(req);
                response = resp.to_string();
            }

        } else {
            response = Koby::NOT_FOUND_RESPONSE.to_string();
        }

        socket.write(response.data(), response.length());
        socket.close();
    }
}

void Server::get(std::string route, RouteHandler handle) {
    if (route_map[route].contains(Method::GET)) {
        Koby::route_error("GET", route);
    }
    route_map[route][Method::GET] = handle;
}

void Server::post(std::string route, RouteHandler handle) {
    if (route_map[route].contains(Method::POST)) {
        Koby::route_error("POST", route);
    }
    route_map[route][Method::POST] = handle;
}

void Server::del(std::string route, RouteHandler handle) {
    if (route_map[route].contains(Method::DELETE)) {
        Koby::route_error("DELETE", route);
    }
    route_map[route][Method::DELETE] = handle;
}

} // namespace Koby
