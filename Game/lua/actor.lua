package.path = package.path .. ';/home/looper/tool/skynet/lualib/?.lua;/home/looper/tool/skynet/lualib/?/init.lua'
package.cpath = package.cpath .. ';/home/looper/tool/skynet/luaclib/?.so'
local skynet = require "skynet"

skynet.start(function()
    skynet.error("[Pmain] start")
    local ping1 = skynet.newservice("ping")
    local ping2 = skynet.newservice("ping")
    
    skynet.send(ping1, "lua", "start", ping2)
    skynet.exit()
end)