#include <iostream>
#include <boost/asio.hpp>
#include <boost/asio/co_spawn.hpp>
#include <boost/asio/detached.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/signal_set.hpp>
#include <boost/asio/write.hpp>

using boost::asio::awaitable;
using boost::asio::co_spawn;
using boost::asio::detached;
using boost::asio::use_awaitable;
using boost::asio::ip::tcp;
namespace this_coro = boost::asio::this_coro;

awaitable<void> echo(tcp::socket socket)
{
    try
    {
        char data[1024];
        for(;;){
            std::size_t n = co_await socket.async_read_some(boost::asio::buffer(data),use_awaitable);
            co_await async_write(socket,boost::asio::buffer(data,n),use_awaitable);
        }
    }
    catch(const std::exception& e)
    {
        std::cerr <<"Exception: "<< e.what() << '\n';
    }
    
}

awaitable<void> listener()
{
    auto executor = co_await this_coro::executor;
    tcp::acceptor acceptor(executor,{tcp::v4(),8080});
    for (;;)
    {
        tcp::socket socket = co_await acceptor.async_accept(use_awaitable);
        co_spawn(executor,echo(std::move(socket)),detached);
    }
    
}

int main(int argc, char *argv[])
{

    try
    {
        boost::asio::io_context io_context(1);
        boost::asio::signal_set signals(io_context, SIGINT, SIGTERM);
        signals.async_wait([&](auto, auto)
                           { io_context.stop(); });
        co_spawn(io_context,listener,detached);
        io_context.run();
    }
    catch (const std::exception &e)
    {
        std::cerr <<"Exception: "<< e.what() << '\n';
    }
}
