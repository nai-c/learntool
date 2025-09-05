
test_module = {}

test_module.icon = "这是一个图标";

function test_module.func1()
    io.write("这是一个共有函数\n");
end

local function func2()
    print("这是一个私有函数\n");
end

function test_module.func3()
    func2();
end


return test_module;