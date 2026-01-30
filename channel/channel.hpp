#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include "../server/server.hpp"

class Channel
{
private:
    std::string _name;
    std::string _topic;
    std::map<int, std::string> _clients;
    std::map<char, std::string> _modes;
    std::set<std::string> _operator;

public:
    Channel();
    Channel(const std::string &);
    ~Channel();

    void add_client(int, const std::string);
    void remove_client(int);
    bool is_member(int) const;
    bool is_operator(const std::string &) const;
    std::map<int, std::string> get_clients() const;

    bool is_empty();

    // MODE COMMAND
    void add_mode(char, std::string);
    void remove_mode(char, std::string = "");
    std::pair<std::string, std::string> get_modes() const;

    // TOPIC Command
    std::string get_topic() const;
    void set_topic(const std::string &);
    bool has_mode(char) const;
};

#endif