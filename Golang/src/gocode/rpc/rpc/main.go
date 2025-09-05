package main

import (
	"fmt"
)

func Add(a, b int) int {
	total := a + b
	return total
}

type Company struct {
	Name    string
	Address string
}
type Employee struct {
	Name    string
	company Company
}

type PrintResult struct {
	Info string
	Err  error
}

/*
客户端:
 1. 建立tcp/http
 2. employee序列化成json字符串
 3. 发送json字符串
 4. 等待服务器发送结果
 5. 将服务器返回的数据解析成PrintResult对象 反序列化

服务端:
 1. 监听网络端口 80
 2. 读取数据-二进制的json数据
 3. 对数据进行反序列化Employee
 4. 开始处理业务逻辑
 5. 将服务器返回的数据解析成PrnitResult对象-序列化
 6. 数据返回
*/
// func RpcPrintln(employee Employee) PrintResult {

// }

func main() {
	fmt.Println(Add(1, 2))
	fmt.Println(Employee{
		Name: "bobby",
		company: Company{
			Name:    "wyu",
			Address: "renzhi",
		},
	})
}
