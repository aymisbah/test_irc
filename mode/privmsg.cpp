#include "../server/server.hpp"

void Server::privmsg(const std::string &receiver, const std::string &line, const int fd)
{
    std::string full_message;
    if (line.empty()){
        // :ServerName 412 <Nickname> :No text to send
        full_message = ":ServerName 412 " + _clients[fd].get_nickname() + " :No text to send";
        send_response(fd, full_message);
        return ;
    }
    std::map<std::string, Channel>::const_iterator it = _channels.find(receiver);

    if (receiver[0] == '#')
    {
        std::cout << "sending to a channel\n";
        if (it == _channels.end())
        {
            full_message = ":ircserver 401 " + _clients[fd].get_nickname() + " " + receiver + " :No such channel";
            std::cout << full_message << std::endl;
            send_response(fd, full_message);
            return;
        }
        else
        {
            for (std::map<int, std::string>::const_iterator it2 = it->second.get_clients().begin(); it2 != it->second.get_clients().end(); ++it2)
            {
                if (fd != it2->first)
                {
                    full_message = ":" + _clients[fd].get_nickname() + " PRIVMSG " + receiver + " :" + line;
                    send_response(it2->first, full_message);
                }
            }
        }
    }
    else
    {
        std::cout << "Sending to a user\n";
        // full_message;
        for (std::map<int, Client>::const_iterator it2 = _clients.begin(); it2 != _clients.end(); ++it2)
        {
            /* code */
            if (it2->second.get_nickname() == receiver)
            {
                full_message = ":" + _clients[fd].get_nickname() + " PRIVMSG " + receiver + " :" + line;
                send_response(it2->first, full_message);
                return;
            }
        }
        full_message = ":ircserver 401 " + _clients[fd].get_nickname() + " " + receiver + " :No such nick";
        send_response(fd, full_message);
    }
}