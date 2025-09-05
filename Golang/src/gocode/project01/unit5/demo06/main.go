package main

import "fmt"

var num int = test()

func test() int{
	fmt.Println("test func")
	return 10
}

func init(){
	fmt.Println("init函数执行?!")
}

func main(){
	fmt.Println("main function ")
}