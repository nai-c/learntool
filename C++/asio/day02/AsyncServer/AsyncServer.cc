#include <iostream>
#include "CSession.hpp"
#include "CServer.hpp"

int main(int argc, char const *argv[])
{
    try
    {
        boost::asio::io_context ioc;
        CServer s(ioc,8080);
        ioc.run();
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
    return 0;
}
