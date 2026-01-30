#include "../server/server.hpp"

void Server::topic(const std::string &channelname, const std::string &line, const int fd)
{
    std::map<std::string, Channel>::iterator it = _channels.find(channelname);

    if (it == _channels.end())
        return;

    if (line.empty())
    {
        // print the current topic
        if (it->second.get_topic().empty())
        {
            std::cout << "RPL_NOTOPIC (331)" << it->first << ":No topic is set" << std::endl;
        }
        else
        {
            // 332 send the topic
            std::cout << "RPL_TOPIC (332) " << it->first << ":" << it->second.get_topic() << std::endl;
        }
    }
    else
    {
        // change topic
        if (!it->second.is_member(fd))
            std::cout << "ERR_NOTONCHANNEL (442) Client not Found" << std::endl;
        else
        {
            if (it->second.has_mode('t') && !it->second.is_operator(_clients[fd].get_nickname()))
            {
                std::cout << "ERR_CHANOPRIVSNEEDED (482) You're not channel operator" << std::endl;
                return;
            }
            it->second.set_topic(line);
        }
    }
}