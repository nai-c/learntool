package main

import (
	"fmt"
	"gocode/project01/unit10/demo06/person"
)


func main()  {
	p := person.NewPerson("丽丽")
	p.SetAge(20)
	fmt.Println(p.GetAge())
}