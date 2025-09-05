package main

import "fmt"

func main() {
	slice := make([]int,4,20)
	fmt.Printf("slice: %v\n", slice)
	fmt.Println(len(slice),cap(slice))
	slice[0]=66
	slice[1]=99
	
	slice2 := []int{1,4,7}
	fmt.Println(slice2)
	fmt.Println(len(slice2),cap(slice2))


}