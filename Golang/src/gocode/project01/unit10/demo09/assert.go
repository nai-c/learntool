package main

import (
	"fmt"
)

type SayHello interface {
	//声明没有实现的方法
	sayHello()
}

type Chinese struct {
	
}

func (p Chinese) sayHello() {
	fmt.Println("你好")
}

// 特有
func (p Chinese) niuyangge() {
	fmt.Println("niuyangge")
}

type American struct {

}

func (p American) disco() {
	fmt.Println("disco")
}

func (p American) sayHello() {
	fmt.Println("Hello")
}

func greet(s SayHello) {
	s.sayHello()
	// 断言:
	// if ch, flag := s.(Chinese);flag {

	// 	ch.niuyangge()
	// } else {
	// 	fmt.Println("美国人不会")
	// }
	switch s :=s.(type){
	case Chinese:
		ch := s
		ch.niuyangge()
	case American:
		am := s
		am.disco()
	}
}

func main() {
	c := Chinese{}
	a := American{}
	greet(a)
	greet(c)

}
