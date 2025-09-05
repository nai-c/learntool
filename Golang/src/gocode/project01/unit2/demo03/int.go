package main

// import "fmt"
// import "unsafe"
import (
	"fmt"
	"unsafe"
)

func main() {
	//定义一个整数类型
	var num1 int8 = 120
	fmt.Println(num1)
	var num2 uint8 = 230
	fmt.Println(num2)

	var num3 = 25
	fmt.Printf("num3的类型是: %T", num3)
	fmt.Println("")
	fmt.Println(unsafe.Sizeof(num3))
}
