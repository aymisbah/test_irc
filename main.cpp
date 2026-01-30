#include "server/server.hpp"

int main(int ac, char **av)
{
    (void)av;
    if (ac != 3)
    {
        std::cout << "Invalid input." << std::endl;
        return -1;
    }
    int port = atoi(av[1]);
    if (!port){
        std::cout << "Invalid input." << std::endl;
        return -1;
    }

    // Server server()
    if (server(port, av[2]) == -1)
        return -1;
    return 0;
}