#include "server.hpp"

Server::Server(const int &port, const std::string &pass) : _port(port), _pass(pass) {}

Server::~Server() {}

void Server::set_channel(const std::string &name)
{
    _channels[name] = Channel(name);
}

void Server::send_response(int fd, const std::string &message)
{
    std::string final_msg = message + "\r\n";
    send(fd, final_msg.c_str(), final_msg.length(), 0);
}

int server(const int &port, const std::string &pass)
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    // std::map<int, Client> clients;
    Server _server(port, pass);
    _server.set_channel("#aa");

    if (server_fd == -1)
    {
        std::cerr << "Failed to create socket" << std::endl;
        return -1;
    }
    std::cout << "Socket created successfully with file descriptor: " << server_fd << std::endl;

    struct sockaddr_in address;

    memset(&address, 0, sizeof(address));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        std::cerr << "Bind failed" << std::endl;
        close(server_fd);
        return -1;
    }

    if (listen(server_fd, 3) < 0)
    {
        std::cerr << "Listen failed" << std::endl;
        close(server_fd);
        return -1;
    }

    fcntl(server_fd, F_SETFL, O_NONBLOCK);
    std::vector<struct pollfd> fds;

    struct pollfd pfd;
    pfd.fd = server_fd;
    pfd.events = POLLIN;
    pfd.revents = 0;
    fds.push_back(pfd);

    while (true)
    {
        int poll_count = poll(fds.data(), fds.size(), -1);
        if (poll_count == -1)
        {
            std::cerr << "Poll error" << std::endl;
            break;
        }

        for (size_t i = 0; i < fds.size(); ++i)
        {
            if (fds[i].revents & POLLIN)
            {
                if (fds[i].fd == server_fd)
                {
                    std::cout << fds[i].fd << '\t' << server_fd << std::endl;
                    struct sockaddr_in client_add;
                    memset(&client_add, 0, sizeof(client_add));
                    socklen_t client_len = sizeof(client_add);

                    int new_fd = accept(fds[i].fd, (struct sockaddr *)&client_add, &client_len);
                    if (new_fd == -1)
                    {
                        std::cerr << "Accept failed" << std::endl;
                    }
                    else
                    {
                        struct pollfd new_pfd;
                        new_pfd.fd = new_fd;
                        new_pfd.events = POLLIN;
                        new_pfd.revents = 0;
                        fds.push_back(new_pfd);
                        std::cout << "New connection accepted, fd: " << new_fd << std::endl;

                        Client new_client(new_fd);
                        char ip_str[INET_ADDRSTRLEN];
                        inet_ntop(AF_INET, &client_add.sin_addr, ip_str, INET_ADDRSTRLEN);
                        new_client.set_ipadd(std::string(ip_str));
                        _server._clients[new_fd] = new_client;
                    }
                }
                else
                {
                    char tmp_buffer[1024];
                    ssize_t bytes_received = recv(fds[i].fd, tmp_buffer, sizeof(tmp_buffer) - 1, 0);
                    if (bytes_received > 0)
                    {
                        tmp_buffer[bytes_received] = '\0';
                        std::string new_buff = _server._clients[fds[i].fd].get_buffer() + tmp_buffer;
                        _server._clients[fds[i].fd].set_buffer(new_buff);
                        size_t pos;
                        while ((pos = _server._clients[fds[i].fd].get_buffer().find("\n")) != std::string::npos)
                        {
                            std::string command = _server._clients[fds[i].fd].get_buffer().substr(0, pos);
                            _server._clients[fds[i].fd].erase_buffer(pos + 1);
                            // std::cout << ">>>>>>>>" << clients[fds[i].fd].get_buffer() << "<<<<<<<<<" << std::endl;

                            std::stringstream ss(command);
                            std::string cmd;
                            ss >> cmd;

                            // std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

                            // TODO PASS cmd

                            if (cmd == "NICK")
                            {
                                std::string nickname;
                                ss >> nickname;
                                _server._clients[fds[i].fd].set_nickname(nickname);
                                std::cout << "nickname: " << _server._clients[fds[i].fd].get_nickname() << std::endl;
                            }

                            else if (cmd == "USER")
                            {
                                std::string tmp_ss;
                                ss >> tmp_ss;
                                _server._clients[fds[i].fd].set_username(tmp_ss);
                                std::cout << "username: " << _server._clients[fds[i].fd].get_username() << std::endl;
                                if (ss)
                                {
                                    ss >> tmp_ss;
                                    _server._clients[fds[i].fd].set_hostname(tmp_ss);
                                    std::cout << "hostname: " << _server._clients[fds[i].fd].get_hostname() << std::endl;
                                }
                                if (ss)
                                {
                                    ss >> tmp_ss;
                                    _server._clients[fds[i].fd].set_servername(tmp_ss);
                                    std::cout << "servername: " << _server._clients[fds[i].fd].get_servername() << std::endl;
                                }
                                if (ss)
                                {
                                    ss >> std::ws;
                                    if (ss.peek() == ':')
                                        ss.ignore();
                                    std::getline(ss, tmp_ss);
                                    _server._clients[fds[i].fd].set_realname(tmp_ss);
                                    std::cout << "realname: " << _server._clients[fds[i].fd].get_realname() << std::endl;
                                }
                            }
                            else if (cmd == "MODE")
                            {
                                std::string _mode;
                                std::getline(ss, _mode);
                                // std::cout << "_mode" << _mode << std::endl;
                                _server.mode(_mode, 4);
                            }
                            else if (cmd == "TOPIC")
                            {
                                std::string _topic;
                                std::string channelname;
                                ss >> channelname;
                                std::getline(ss, _topic);
                                _server.topic(channelname, _topic, 4);
                            }
                            else if (cmd == "PRIVMSG")
                            {
                                std::string _privmsg;
                                std::string receiver;
                                ss >> receiver;
                                ss >> std::ws;
                                if (ss.peek() == ':')
                                {
                                    ss.ignore();
                                    std::getline(ss, _privmsg);
                                }
                                else
                                {
                                    ss >> _privmsg;
                                }
                                _server.privmsg(receiver, _privmsg, 4);
                            }
                            else if (cmd == "JOIN")
                            {
                                std::string channel;
                                ss >> channel;

                                if (channel.empty())
                                {
                                    // send ERR_NEEDMOREPARAMS later
                                    continue;
                                }
                                _server.join(fds[i].fd, channel, _server._clients[fds[i].fd]);
                            }
                        }
                    }
                    else if (bytes_received <= 0)
                    {
                        std::cout << "Connection closed, fd: " << fds[i].fd << std::endl;
                        close(fds[i].fd);
                        _server._clients.erase(fds[i].fd);
                        fds.erase(fds.begin() + i);
                        --i;
                    }
                }
            }
        }
    }
    close(server_fd);
    return 0;
}