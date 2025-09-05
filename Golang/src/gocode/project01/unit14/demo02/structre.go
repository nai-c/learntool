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

	i2 :=reValue.Interface()
	n,flag := i2.(Student)
	if flag {
		fmt.Printf("n.Name: %v\n", n.Name)
		fmt.Printf("n.Age: %v\n", n.Age)
	}	
}


type Student struct{
	Name string
	Age int
}

func main() {
	stu :=  Student{
		Name : "丽丽",
		Age : 18,
	}
	testReflect(stu)
}