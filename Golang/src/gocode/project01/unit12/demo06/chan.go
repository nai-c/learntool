package main

import (
	"fmt"
)

func main() {
	//make 初始化,可以放3个int类型的数据
	var intChan chan int = make(chan int,3)

	fmt.Println("int chan is value: ",intChan)

	intChan<-10
	num:=23
	intChan <- num
	intChan <- 40
	close(intChan)

	//不能超出容量
	//读取数据
	fmt.Println("channel length: ",len(intChan),"cap:",cap(intChan))
	num1 := <- intChan
	num2 := <- intChan
	num3 := <- intChan
	fmt.Println(num1,num2,num3)

	var intch chan int = make(chan int,100)

	for i := 0; i < 100; i++ {
		intch <- i
	}
	//for range 前要关闭管道 否则会有deadlock错误
	close(intch)
	for v := range intch{
		fmt.Println("value = ",v)
	}
}