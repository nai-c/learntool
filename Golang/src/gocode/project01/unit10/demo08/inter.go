package main

import (
	"fmt"
)

type SayHello interface{
	//声明没有实现的方法
	sayHello()
}

type Chinese struct{
	name string
}

func (p Chinese) sayHello()  {
	fmt.Println("你好")
}

type American struct{
	name string
}

func (p American) sayHello()  {
	fmt.Println("Hello")
}


func greet(s SayHello)  {
	s.sayHello()
}


type integer int
func (i integer)sayHello()  {
	fmt.Println("say hi + ",i)
}


func main() {

	var arr[3]SayHello
	arr[0] = American{"rose"}
	arr[1] = Chinese{"丽丽"}
	arr[2] = Chinese{"菲菲"}

	fmt.Println(arr)


	var i integer =10;
	i.sayHello()
	c := Chinese{}
	
	a := American{}

	greet(a)

	greet(c)
	var s SayHello = c
	s.sayHello()
}