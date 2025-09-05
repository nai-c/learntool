package main

import (
	"fmt"
)

func main() {
	var intchan2 chan<- int=make(chan<- int,3)
	intchan2<-20
	// num := <- intchan2
	fmt.Printf("intchan2: %v\n", intchan2)	

	var intchan3 <-chan int
	if intchan3 != nil {
		num1 := <-intchan3
		fmt.Printf("num1: %v\n", num1)
	}

}