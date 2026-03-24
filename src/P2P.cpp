#include "P2P.hpp"
#include <atomic>
#include <exception>
#include <iostream>
#include <thread>

// Modified from the example on https://www.boost.org/doc/user-guide/task-networking.html
std::atomic<bool> connected{false};

Peer::Peer()
{
}

void Peer::receiveMessages(tcp::socket &socket)
{
    try
    {
        char data[1024]; // For chat history, we can just log this to a file on both host
        while (true)
        {
            std::memset(data, 0, sizeof(data));
            boost::system::error_code error;
            size_t length = socket.read_some(boost::asio::buffer(data), error);
            if (error == boost::asio::error::eof)
            {
                std::cout << "Connection closed by peer." << std::endl;
                connected = false;
                break;
            }
            else if (error)
            {
                throw boost::system::system_error(error);
            }
            std::cout << "\n Peer: " << data << "\n You ";
            std::cout.flush();
        }
    }
    catch (std::exception &e)
    {
        std::cerr << "Receive Error" << e.what() << std::endl;
    }
}

void Peer::sendMessages(tcp::socket &socket)
{
    try
    {
        std::string message;
        while (connected)
        {
            std::cout << "You: ";
            std::getline(std::cin, message);
            if (message == "/quit")
            {
                socket.close();
                break;
            }
            boost::asio::write(socket, boost::asio::buffer(message));
        }
    }
    catch (std::exception &e)
    {
        std::cerr << "Send Error" << e.what() << std::endl;
    }
}

void Peer::runPeer(boost::asio::io_context &io_context, const std::string &peer_ip, int peer_port, int local_port)
{
    try
    {
        tcp::acceptor acceptor(io_context, tcp::endpoint(tcp::v4(), local_port));
        tcp::socket socket(io_context);

        // Attempt outgoing connection
        if (!peer_ip.empty())
        {
            std::cout << "Trying to connect to peer " << peer_ip << ":" << peer_port << "..." << std::endl;
        }
        else
        {
            std::cout << "Waiting for a peer to connect on port " << local_port << "..." << std::endl;
            acceptor.accept(socket);
        }
        std::cout << "Connected!\n";
        connected = true;

        std::thread receive_thread(&Peer::receiveMessages, this, std::ref(socket));
        sendMessages(socket);
        receive_thread.join();
    }
    catch (std::exception &e)
    {
        std::cerr << "Error " << e.what() << std::endl;
    }
}

Peer::~Peer()
{
}
