package main

import (
	"fmt"
	"net"
)

func process(conn net.Conn)  {
	defer conn.Close()

	for{
		buf := make([]byte,1024)

		n,err := conn.Read(buf)
		if err != nil {
			return
		}
		fmt.Println(string(buf[0:n]))
	}
}

func main() {
	fmt.Println("server start .....")

	ln, err := net.Listen("tcp", "127.0.0.1:8888")

	if err != nil {
		fmt.Printf("err: %v\n", err)
		return
	}

	for {
		conn, err := ln.Accept()
		if err != nil {
			fmt.Println("client wait error ", err)
		} else {
			fmt.Println("connect success conn: ", conn, "client infomation:", conn.RemoteAddr().String())
		}
		
		go process(conn)

	}
}
