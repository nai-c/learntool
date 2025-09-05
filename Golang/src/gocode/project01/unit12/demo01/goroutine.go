package main

import (
	"fmt"
	"strconv"
	"time"
)

func test(){
	for i := 1; i <=10; i++ {
		fmt.Println("\033[33mhello golang +",strconv.Itoa(i))
		//阻塞1秒 choke up one seconds
		time.Sleep(time.Second)
	}
}

func main() {//主线程
	go test()	//开启协程
	
	for i := 1; i <=5; i++ {
		fmt.Println("\033[34mhello msb +",strconv.Itoa(i))
		//阻塞1秒 seconds
		time.Sleep(time.Second)
	}
}