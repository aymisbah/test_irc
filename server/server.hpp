#ifndef SERVER_HPP
#define SERVER_HPP

#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <cstring>
#include <fcntl.h>
#include <poll.h>
#include <vector>
#include <map>
#include <arpa/inet.h>
#include <sstream>
#include <set>
#include <cctype>
#include <algorithm>
#include <stdlib.h>

#include "../client/client.hpp"
#include "../channel/channel.hpp"

class Channel;

class Server
{
private:
    int _port;
    std::string _pass;
    std::map<std::string, Channel> _channels;

public:
    std::map<int, Client> _clients;
    Server(const int &, const std::string &);
    ~Server();

    void set_channel(const std::string &);

    // MODE Command
    void mode(const std::string &, const int);
    int mode_helper(std::string, const int);

    // TOPIC Command
    void topic(const std::string &, const std::string &, const int);

    // PRIVMSG Command
    void privmsg(const std::string &, const std::string &, const int);

    // Send response
    void send_response(int, const std::string &);
    void join(int fd, const std::string &channelName, Client &client);
};
int server(const int &, const std::string &);

#endif