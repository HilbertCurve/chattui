#include "P2P.hpp"
#include <iostream>
#include <ncurses.h>
#include <panel.h>

// Default Settings we can move to external header later

int main(int argc, char const *argv[])
{

    // Testing p2p
    Peer peer = Peer();

    std::string peer_ip;
    int peer_port = 0;
    int local_port;

    std::cout << "Enter local port to listen on: ";
    std::cin >> local_port;

    std::cout << "Enter peer IP (leave blank to wait for connection): ";
    std::cin.ignore();
    std::getline(std::cin, peer_ip);

    if (!peer_ip.empty())
    {
        std::cout << "Enter peer's port: ";
        std::cin >> peer_port;
    }

    boost::asio::io_context io_context;
    peer.runPeer(io_context, peer_ip, peer_port, local_port);

    return 0;
}
