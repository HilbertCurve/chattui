#pragma once
#include <boost/asio.hpp>
using boost::asio::ip::tcp;

class Peer
{
  public:
    Peer();
    void receiveMessages(tcp::socket &socket);
    void runPeer(boost::asio::io_context &io_context, const std::string &peer_ip, int peer_port, int local_port);
    void sendMessages(tcp::socket &socket);
    void setPeer(int local_port, int peer_port, const std::string &peer_ip);
    ~Peer();

  private:
    // Utilize these later
    int local_port = -1; // Port to listen for other peer connections
    int peer_port = -1;  // Port to peer to connect to
};
