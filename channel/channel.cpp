#include "channel.hpp"

Channel::Channel() {}

Channel::Channel(const std::string &name) : _name(name) {}

Channel::~Channel() {}

void Channel::add_client(int fd, const std::string clientname)
{
    _clients[fd] = clientname;
}

void Channel::remove_client(int fd)
{
    _clients.erase(fd);
}

bool Channel::is_member(int fd) const
{
    if (_clients.find(fd) != _clients.end())
        return true;
    return false;
}

bool Channel::is_operator(const std::string &clientname) const
{
    if (_operator.find(clientname) != _operator.end())
        return true;
    return false;
}

std::map<int, std::string> Channel::get_clients() const
{
    return _clients;
}

bool Channel::is_empty()
{
    return _clients.empty();
}

// MODE Command

void Channel::add_mode(char mode, std::string param)
{
    std::cout << "DEBUG: Adding mode " << mode << " with param: " << param << " to Channel: " << _name << std::endl;
    if ('o' == mode)
        _operator.insert(param);
    else
        _modes[mode] = param;
}

void Channel::remove_mode(char mode, std::string param)
{
    if ('o' == mode)
        _operator.erase(param);
    else
        _modes.erase(mode);
}

std::pair<std::string, std::string> Channel::get_modes() const
{
    std::string mode_str = "+";
    std::string param_str = "";

    for (std::map<char, std::string>::const_iterator it = _modes.begin(); it != _modes.end(); ++it)
    {
        /* code */
        mode_str += it->first;
        if (!it->second.empty())
        {
            if (!param_str.empty())
                param_str += " ";
            param_str += it->second;
        }
    }
    // std::cout << "mode_str: " << mode_str << "\t" << "param_str: " << param_str << std::endl;
    return std::make_pair(mode_str, param_str);
}

// TOPIC Command

std::string Channel::get_topic() const
{
    return _topic;
}

void Channel::set_topic(const std::string &topic)
{
    _topic = topic;
}

bool Channel::has_mode(char mode) const
{
    if (_modes.find(mode) != _modes.end())
        return true;
    return false;
}