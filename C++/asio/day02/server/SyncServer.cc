#include <boost/asio.hpp>
#include <iostream>
#include <set>
#include <memory>
using namespace boost::asio::ip;
using namespace std;
const int MAX_LENGTH = 1024;
using socket_ptr=std::shared_ptr<tcp::socket>;
std::set<std::shared_ptr<std::thread>> thread_set;

void session(socket_ptr sock)
{
    try
    {
        for(;;)
        {
            char data[MAX_LENGTH];
            memset(data,'\0',MAX_LENGTH);
            boost::system::error_code error;
            // size_t length = boost::asio::read(sock,boost::asio::buffer(data,MAX_LENGTH),error);
            size_t length = sock->read_some(boost::asio::buffer(data,MAX_LENGTH),error);
            
            if(error == boost::asio::error::eof)
            {
                cout<<"connection closed by peer"<<endl;
                break;
            }else if(error)
            {
                throw boost::system::system_error(error);
            }
            cout<<"receive from "<<sock->remote_endpoint().address().to_string()<<endl;
            cout<<"receive message is "<<data<<endl;
            // echo  对方
            boost::asio::write(*sock,boost::asio::buffer(data,length));
        }
    }
    catch(const std::exception& e)
    {
        std::cerr <<"Exception: "<< e.what() << '\n';
    }
    
}

void server(boost::asio::io_context& io_context,uint16_t port)
{
    tcp::acceptor a(io_context,tcp::endpoint(tcp::v4(),port));
    for(;;){
        socket_ptr socket(new tcp::socket(io_context));
        a.accept(*socket);
        auto t = std::make_shared<std::thread>(session,socket);
        thread_set.insert(t);
    }
}

int main()
{
    try
    {
        boost::asio::io_context ioc;
        server(ioc,8080);
        for(auto&t:thread_set){
            t->join();
        }
    }
    catch(const std::exception& e)
    {
        std::cerr <<"Exception: "<< e.what() << '\n';
    }
    return 0;
}