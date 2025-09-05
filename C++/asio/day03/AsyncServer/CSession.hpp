#pragma once

#include <iostream>
#include <boost/asio.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <queue>
#include <map>
#include <memory>
#include "CServer.hpp"
#include "const.hpp"


using namespace boost::asio::ip;
class CServer;
class MsgNode
{
    friend class CSession;

public:
    MsgNode(char * msg, short max_len):_total_len(max_len + HEAD_LENGTH),_cur_len(0){
        _data = new char[_total_len+1]();
        //转为网络字节序
        int max_len_host = boost::asio::detail::socket_ops::host_to_network_short(max_len);
        memcpy(_data, &max_len_host, HEAD_LENGTH);
        memcpy(_data+ HEAD_LENGTH, msg, max_len);
        _data[_total_len] = '\0';
    }
    MsgNode(short max_len) : _total_len(max_len), _cur_len(0)
    {
        _data = new char[_total_len + 1]();
    }
    ~MsgNode()
    {
        delete[] _data;
    }
    void Clear()
    {
        ::memset(_data, 0, _total_len);
        _cur_len = 0;
    }

private:
    short _cur_len;
    short _total_len;
    char *_data;
};

class CSession : public std::enable_shared_from_this<CSession>
{
public:
    CSession(boost::asio::io_context &io_context, CServer *server) : _socket(io_context), _server(server), _b_close(false), _b_head_parse(false)
    {
        boost::uuids::uuid a_uuid = boost::uuids::random_generator()();
        _uuid = boost::uuids::to_string(a_uuid);
        _recv_head_node = std::make_shared<MsgNode>(HEAD_LENGTH);
    }

    tcp::socket &Socket()
    {
        return _socket;
    }

    void Start();
    std::string &GetUuid();
    void Send(char *msg, int max_length);

    std::shared_ptr<CSession> SharedSelf() { return shared_from_this(); }
    void Close();
    ~CSession();

private:
    void PrintRecvData(char* data,int length);
    void HandleReadHead(const boost::system::error_code &error, size_t bytes_transferred, std::shared_ptr<CSession> _self_shared);
    void HandleReadMsg(const boost::system::error_code &error, size_t bytes_transferred, std::shared_ptr<CSession> _self_shared);
    void HandleRead(const boost::system::error_code &error, size_t bytes_transferred, std::shared_ptr<CSession> _self_shared);
    void HandleWrite(const boost::system::error_code &error, std::shared_ptr<CSession> _self_shared);
    tcp::socket _socket;
    char _data[MAX_LENGTH];
    CServer *_server;
    std::string _uuid;

    bool _b_close;
    std::queue<std::shared_ptr<MsgNode>> _send_que;
    std::mutex _send_lock;

    // 收到的消息结构
    std::shared_ptr<MsgNode> _recv_msg_node;
    bool _b_head_parse;
    // 收到的头部结构
    std::shared_ptr<MsgNode> _recv_head_node;
};
