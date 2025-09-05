package main

import (
	"bufio"
	"fmt"
	"net"
	"os"
)

func main() {
	fmt.Println("client start........")
	// 调用dial函数: 参数指定tcp  指定ip+port
	conn,err := net.Dial("tcp","127.0.0.1:8888")
	if err != nil {
		fmt.Println("client connect error:",err)
		return
	}
	fmt.Printf("conn: %v\n", conn)

	reader := bufio.NewReader(os.Stdin)

	str,err := reader.ReadString('\n')
	if err !=nil {
		fmt.Println("stdin error ,err",err)
	}

	n,err := conn.Write([]byte(str))
	if err != nil {
		fmt.Printf("err: %v\n", err)
	}

	fmt.Println("send client success , byte :",n)
}