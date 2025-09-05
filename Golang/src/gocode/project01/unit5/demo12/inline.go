package main

import "fmt"

func main() {
	fmt.Println(len("golang"))

	num := new(int)

	fmt.Printf("type: %T,num value: %v ,num address:%v,num ptr:%v",
		num, num, &num, *num)

}
