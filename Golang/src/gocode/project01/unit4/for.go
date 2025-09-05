package main

import (
	"fmt"
)

func main() {
	for i := 0; i < 5; i++ {
		fmt.Println("hello golang")
	}

	var str string = "hello golang"
	for i := 0; i < len(str); i++ {
		fmt.Printf("%c \n", str[i])
	}

	var str1 string = "hello golang你好"
	for i, value := range str1 {
		fmt.Printf("index: %d,value: %c \n", i, value)
		if i == 4 {
			break
		}
	}
}
