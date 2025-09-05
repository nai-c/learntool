package main

import (
	"fmt"
	"time"
)

// func asyncPrint() {
// 	for {
// 		time.Sleep(time.Second)
// 		fmt.Println("bobby")
// 	}
// }

func main() {
	// 主从随死
	// go asyncPrint()

	//匿名函数启动goroutine
	// go func ()  {
	// 	for {
	// 		time.Sleep(time.Second)
	// 		fmt.Println("bobby")
	// 	}
	// }()

	// 1.闭包2.for循环的问题 每个变量会被重用
	//每次for循环的时候,i变量会被重用,当进行导第二轮的for循环的时候 i就变了
	for i := 0; i < 100; i++ {
		//第一种解决办法 tmp :=i
		go func(i int) {
			fmt.Println(i)
		}(i)//值传递
	}
	fmt.Println("main goroutine")
	time.Sleep(10 * time.Second)

}
