package main

import "fmt"

func main() {
	var arr1 [3]int = [3]int{3,6,9}
	fmt.Println(arr1)
	test1(&arr1)
	fmt.Println(arr1)//3 6 9

	var arr2 = [3]int{1,4,7}
	fmt.Println(arr2)

	var arr3 =[...]int{4,5,3,6}
	fmt.Println(arr3)

	var arr4 = [...]int{2:66,0:33,3:88}
	fmt.Printf("arr4: %v\n", arr4)
	fmt.Printf("arr4: %T\n", arr4)

}

func test1(arr *[3]int){
	(*arr)[0] = 7
}