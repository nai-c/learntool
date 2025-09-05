local socket = require("socket")

-- 创建 TCP 套接字
local client = assert(socket.tcp())
-- 连接到服务器
assert(client:connect("127.0.0.1", 8080))

print("Connected to server, type 'exit' to quit")

while true do
    -- 读取用户输入
    io.write("Enter message: ")
    local message = io.read()

    -- 发送数据到服务器
    assert(client:send(message .. "\n"))

    -- 如果输入了 'exit'，则退出循环
    if message == "exit" then
        break
    end

    -- 接收服务器的响应
    local response, err = client:receive()
    if err then
        print("Error:", err)
        break
    end

    print("Server response:", response)
end

-- 关闭套接字
client:close()
