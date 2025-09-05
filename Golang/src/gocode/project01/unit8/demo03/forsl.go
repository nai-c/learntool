package main
import "fmt"

func main() {
	slice := []int{66,88,99,100}
	//for
	for i := 0; i < len(slice); i++ {
		fmt.Printf("slice[%v] = %v\t",i,slice[i])
	}
	//for range
	for i,v := range slice {
		fmt.Printf("index: %v, value: %v\n",i,v)
	}

}