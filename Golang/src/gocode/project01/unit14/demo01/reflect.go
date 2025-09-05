package main

import (
	"fmt"
	"reflect"
)

func testReflect(i interface{})  {
	reType := reflect.TypeOf(i)
	fmt.Printf("reType: %v\n", reType)
	fmt.Printf("reType: %T\n", reType)


	reValue := reflect.ValueOf(i)
	fmt.Printf("reValue: %v\n", reValue)
	fmt.Printf("reValue: %T\n", reValue)


	num2 := 60+reValue.Int()
	fmt.Println(num2)

	i2 :=reValue.Interface()

	n := i2.(int)
	n2 := n+30
	fmt.Printf("n2: %v\n", n2)
}

func main() {
	var num int = 100
	testReflect(num)
}