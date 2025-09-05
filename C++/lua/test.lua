#!/usr/local/bin/lua

print("looper")
-- 单行注释
--[[    多行注释
print("looper")
print("looper")
--]]

-- print(type("Hello world")) --> string
-- print(type(10.4 * 3))      --> number
-- print(type(print))         --> function
-- print(type(type))          --> function
-- print(type(true))          --> boolean
-- print(type(nil))           --> nil

tab1 = { key1 = "val1", key2 = "val2", "val3" }
for k, v in pairs(tab1) do
    print(k .. " - " .. v)
end

-- 返回函数最大值

function max(num1, num2)
    if (num1 > num2) then
        return num1;
    else
        return num2;
    end
end

print("最大值为:" .. max(5, 9))

-- 匿名函数
myprint = function(param)
    print("这是打印函数 - ##", param, '##')
end


function add(num1, num2, functionPrint)
    functionPrint(num1 + num2)
end

myprint(20)
add(2, 5, myprint)


s, e = string.find("www.baidu.com", "baidu")
print(s, e)

-- ".." 用来连接字符串 "#"计算字符串长度==string.len

print(string.len("helloworld"))
print(utf8.len("我是你爸爸"))
-- 字符串操作函数

print("abc 转换大写:", string.upper("abc"));
print("ABC 转换小写:", string.lower("ABC"));
print("Lua 反转:", string.reverse("Lua"))

myArray = { 1, 2, 3, 4, 5, 6, 7, 8, 9 }
print(myArray[1])
print(#myArray)

for i = 1, #myArray do
    print(myArray[i])
end

--- 迭代器

array = { "google", "baidu", "tengxu" }
for key, value in pairs(array) do
    print(key, value)
end
for key, value in ipairs(array) do
    print(key, value)
end



require("test_module")
print(test_module.icon)

test_module.func1();
test_module.func3();
-- 起一个别名
local m = require("test_module")

print(m.icon)
m.func1();

print("-----------协程--------------")

function foo()
    print("协程 foo  开始----")
    local value = coroutine.yield("暂停 foo 的执行")
    print("恢复协程 foo 的执行,传入值为: " .. tostring(value))
    print("foo 结束执行")
end

local co = coroutine.create(foo)

local status, result = coroutine.resume(co)
print(result)

status, result = coroutine.resume(co, 45)
print(result)

-- print("生产者-消费者问题")

-- local newProductor

-- function productor()
--     local i = 0
--     while true do
--         i = i+1;
--         send(i)
--     end
-- end

-- function consumer()
--     while true do
--         local i = receive()
--         print(i)
--     end
-- end

-- function receive()
--     local status,value = coroutine.resume(newProductor)
--     return value;
-- end


-- function send(x)
--     coroutine.yield(x)
-- end


-- newProductor = coroutine.create(productor)
-- consumer();

mysql = require "luasql.mysql"

env = mysql.mysql()
conn = env:connect("ittest", "looper", "123456", "127.0.0.1", 3306)

conn:execute "SET NAMES UTF8"

cur = conn:execute("select * from emp")

row = cur:fetch({}, "a")

file = io.open("emp.txt", "w+")
head = string.format("%2s %5s %5s %1s %2s %10s %2s %10s",
"id","workno","name","gender","age","idcard","workaddress","entrydate")
print(head)

while row do
    var = string.format("%2d %6s %8s %1s %2d %18s %2s %10s\n",
        row.id, row.workno, row.name, row.gender, row.age, row.idcard, row.workaddress, row.entrydate)

    print(var)
    file:write(var)
    row = cur:fetch(row,"a")
end

conn:close()
env:close()


function factorial(n)
    local x =1;
    for i = 2, n do
        x=x*i;
    end
    return x;
end

print("5的阶乘:"..factorial(5))