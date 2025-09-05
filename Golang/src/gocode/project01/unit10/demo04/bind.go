package main

import "fmt"

type integer int

func (i integer) print()  {
	fmt.Println("i = ",i)
}

type Student struct{
	Name string
	Age int
}
func (s *Student)String() string {
	str := fmt.Sprintf("Name = %v, Age = %v",s.Name,s.Age)
	return str;
}


func main() {
	var i integer = 4
	i.print()

	stu :=Student{
		Name:  "lili",
		Age: 20,
	}
	fmt.Println(&stu)
}