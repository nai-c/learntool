package main

import "fmt"

func main() {
	var intarr [6]int = [6]int{3,6,9,1,4,7}

	//定义一个切片名字slice,[]动态变化的数组长度不写,int类型,intarr是原数组
	//[1:3]切片-切出的一段片段-索引:从一开始1开始,到3结束(不包含3)-[1,3)
	// var slice []int = intarr[1:3]
	slice := intarr[1:4]

	slice2 := append(slice,88,20)
	fmt.Printf("slice2: %v\n", slice2)


	fmt.Println("---------------------------")
	fmt.Printf("intarr: %v\n", intarr)
	fmt.Printf("slice: %v\n", slice)
	fmt.Println(len(slice))
	fmt.Println(cap(slice))
	fmt.Println(&intarr[1])
	fmt.Println(&slice[0])
	slice[1]=16
	fmt.Printf("intarr: %v\n", intarr)
	fmt.Printf("slice: %v\n", slice)
}