package main

import "fmt"

//要有相同的字段
type Student struct{
	Age int
}

type Stu = Student

type Person struct{
	Age int
}

func main() {
	p := Person{10}
	s := Student(p)
	fmt.Println(s)
	fmt.Println(p)
}