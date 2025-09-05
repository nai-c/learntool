package main

import "fmt"
//func funcname (args) (retval){

//}
func add (num1 int,num2 int) (int){//返回值只有一个,()可以省略不写
	var sum int =0
	sum+=num1
	sum+=num2
	return sum
}
func cal (num1 int,num2 int) (int,int){//返回值只有一个,()可以省略不写
	var sum int =0
	sum+=num1
	sum+=num2
	result := num1-num2
	return sum,result
}

func main() {
	num1 := 10
	num2 := 20
	sum := num1+num2
	fmt.Printf("sum: %v\n", sum)
	fmt.Println("20+40 =",add(20,40))
	sum,_ = cal(20,40)
	fmt.Println("20+40 =",add(20,40),sum)
}