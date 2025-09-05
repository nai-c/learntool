local socket = require("socket")

-- 创建 TCP 套接字
local server = assert(socket.tcp())
-- 绑定到本地地址和端口
assert(server:bind("*", 8080))
-- 开始监听连接
assert(server:listen())

print("Echo server started, listening on port 8080")

while true do
    -- 等待客户端连接
    local client = server:accept()
    print("Client connected:", client:getpeername())

    -- 处理客户端连接
    while true do
        -- 接收数据
        local data, err = client:receive()
        if err then
            print("Error:", err)
            break
        end

        if data then
            print("Received:", data)
            -- 发送数据回客户端
            client:send(data .. "\n")
        end
    end

    -- 关闭客户端连接
    client:close()
end