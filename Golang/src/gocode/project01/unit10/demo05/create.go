package main

import (
	"fmt"
	sm"gocode/project01/unit10/demo05/model"
)

// type Student struct{
// 	Name string
// }

func main() {
	// s1 := Student{"wang"}
	// fmt.Printf("s1: %v\n", s1)

	// s2:=Student{
	// 	Name: "lili",
	// }
	// fmt.Printf("s2: %v\n", s2)

	// s3 := &Student{"mingming"}
	// fmt.Printf("s3: %v\n", s3)

	// s4 := &Student{
	// 	Name: "nana",
	// }

	// fmt.Printf("s4: %v\n", s4)
	// s := sm.Student{Name: "wenwen"}
	// fmt.Printf("s: %v\n", s)

	s := sm.NewStudent("lili")
	fmt.Printf("s: %v\n", *s)
}