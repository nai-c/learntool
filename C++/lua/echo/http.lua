local socket = require("socket")

-- 创建 TCP 套接字
local server = assert(socket.tcp())
-- 绑定到本地地址和端口
assert(server:bind("*", 8080))
-- 开始监听连接
assert(server:listen())

print("HTTP server started, listening on port 8080")

while true do
    -- 等待客户端连接
    local client = server:accept()
    print("Client connected:", client:getpeername())

    -- 读取客户端请求
    local request = client:receive("*l") -- 读取一行
    print("Request:", request)

    -- 发送 HTTP 响应
    local response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n" ..
                     "<html><body><h1>Hello, Lua HTTP Server!</h1></body></html>"
    client:send(response)

    -- 关闭客户端连接
    client:close()
end
