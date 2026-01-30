#include "../server/server.hpp"

std::vector<std::string> split(const std::string &input)
{
    std::stringstream ss(input);
    std::string segment;
    std::vector<std::string> seglist;

    while (ss >> segment)
    { // Automatically skips whitespace
        seglist.push_back(segment);
    }
    return seglist;
}

int Server::mode_helper(std::string arg, const int fd)
{
    std::cout << "Channel name: " << arg << std::endl;
    if (arg.size() < 1)
    {
        std::cout << "Size < 0\n";
        return -1;
    }
    if (arg[0] != '#')
    {
        std::cout << "# not found\n";
        return -1;
    }
    if (_channels.find(arg) == _channels.end())
    {
        std::cout << "channel not found\n";
        return -1;
    }
    if (!_channels[arg].is_member(fd))
    {
        std::cout << "Client not found in channel: " << arg << std::endl;
        return -1;
    }
    return 0;
}

bool valid_limit(const std::string &arg)
{
    for (size_t i = 0; i < arg.size(); i++)
    {
        if (!isdigit(arg[i]))
            return false;
    }
    return true;
}

void Server::mode(const std::string &line, const int fd)
{
    bool adding = false;
    bool change = false;
    size_t arg_index = 2;

    std::vector<std::string> args = split(line);
    if (mode_helper(args[0], fd) == -1)
    {
        std::cout << "Error\n";
        return;
    }
    // set_channel(args[0]);

    std::string name = args[0];
    // std::cout << "name: " << name << std::endl;
    // set_channel(name);

    // std::cout << args.size() << std::endl;

    if (args.size() == 1)
    {
        std::pair<std::string, std::string> _pair = _channels[name].get_modes();
        std::string flags = _pair.first;
        std::string param = _pair.second;
        std::cout << "Flags: " << flags << "\t" << "Param: " << param << std::endl;
        return;
    }

    std::string tmp = args[1];
    std::string applied_modes = "";
    std::string applied_params = "";
    for (size_t j = 0; j < tmp.size(); ++j)
    {
        if (tmp[j] == '+')
            adding = true;
        else if (tmp[j] == '-')
            adding = false;
        else
        {
            switch (tmp[j])
            {
            case 'i':
                if (adding){
                    _channels[name].add_mode('i', "");
                    applied_modes += "i";
                }
                else
                    _channels[name].remove_mode('i');
                change = true;
                break;
            case 'k':
                if (adding)
                {
                    if (arg_index < args.size())
                    {
                        _channels[name].add_mode('k', args[arg_index]);
                        applied_modes += "k";
                        ++arg_index;
                    }
                }
                else
                    _channels[name].remove_mode('k');
                change = true;
                break;
            case 'l':
                if (adding)
                {
                    if (arg_index < args.size() && valid_limit(args[arg_index]))
                    {
                        _channels[name].add_mode('l', args[arg_index]);
                        applied_modes += "l";
                        applied_params += args[arg_index] + " "; 
                        ++arg_index;
                        change = true;
                    }
                }
                else{
                    _channels[name].remove_mode('l');
                    change = true;
                }
                break;
            case 'o':
                if (arg_index < args.size())
                {
                    if (adding){
                        _channels[name].add_mode('o', args[arg_index]);
                        applied_modes += "o";
                        applied_params += args[arg_index] + " ";
                    }
                    else
                        _channels[name].remove_mode('o', args[arg_index]);
                    ++arg_index;
                    change = true;
                }
                break;
            case 't':
                if (adding){
                    _channels[name].add_mode('t', "");
                    applied_modes += "t";
                }
                else
                    _channels[name].remove_mode('t');
                change = true;
                break;
            default:
                break;
            }
        }
    }
    if (change)
    {
        for (std::map<int, std::string>::const_iterator it = _channels[name].get_clients().begin(); it != _channels[name].get_clients().end(); ++it)
        {
            if (fd != it->first)
            {
                //:<SenderNick> MODE <ChannelName> <ModeString> [OptionalArguments]
                std::string full_message = ":" + _clients[fd].get_nickname() + " MODE " + name + " " + applied_modes + " " + applied_params;
                send_response(it->first, full_message);
            }
        }
    }
}