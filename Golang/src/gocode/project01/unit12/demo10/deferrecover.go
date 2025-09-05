package main

import (
	"fmt"
	"time"
)



func printNum()  {
	for i := 0; i < 10; i++ {
		fmt.Println(i)
	}
}


func devide()  {
	defer func ()  {
		err := recover()
	
		if err != nil {
			fmt.Println("devide error ",err)
		}
	}()
	num1 :=0
	num2 :=20
	ret :=num2/num1
	fmt.Printf("ret: %v\n", ret)
}


func main() {
	go printNum()
	go devide()	
	
	time.Sleep(time.Second *5)
}