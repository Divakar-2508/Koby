#include <netinet/in.h>
#include <string>
#include <sys/socket.h>

namespace bz {
struct TcpSocket {
    TcpSocket(int sock_fd, struct sockaddr_in addr);
    int read(char *buffer, const int len);
    std::string read_to_string();
    int write(const char *buffer, size_t len) const;
    void close() const;

  private:
    const int sock_fd;
    const struct sockaddr_in addr;
};

struct TcpListener {
    TcpListener(int port, in_addr_t addr = INADDR_ANY, int len = 5);
    TcpSocket accept() const;
    ~TcpListener();

  private:
    const int port;
    const int len;
    int socket_fd;
    struct sockaddr_in serv_addr;
};
}; // namespace bz
