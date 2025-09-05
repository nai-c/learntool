package main

import "fmt"

// 定义一个函数：
func test(num int) {
	fmt.Println(num)
}

// 定义一个函数，把另一个函数作为形参：
func test02(num1 int, num2 float32, testFunc func(int)) {
	fmt.Println("-----test02")
	testFunc(50)
}
type myFunc func(int)
// 定义一个函数，把另一个函数作为形参：
func test03(num1 int, num2 float32, testFunc myFunc) {
	fmt.Println("-----test02")
	testFunc(50)
}

func test04(num1 int,num2 int)(int,int){
	ret1 := num1+num2
	ret2 := num1-num2
	return ret1,ret2
}

func test05(num1 int,num2 int)(sum int,sub int){
	sum = num1+num2
	sub = num1-num2
	return
}


func main() {
	//函数也是一种数据类型，可以赋值给一个变量
	a := test                                        //变量就是一个函数类型的变量
	fmt.Printf("a的类型是：%T,test函数的类型是：%T \n", a, test) //a的类型是：func(int),test函数的类型是：func(int)
	//通过该变量可以对函数调用
	a(10) //等价于  test(10)
	//调用test02函数：
	test02(10, 3.19, test)
	test03(10, 3.19, a)

	//自定义数据类型:(相当于起别名) 给int小名myInt
	type myInt int

	var num1 myInt = 30
	fmt.Println(num1)

	var num2 int =30
	num2 = int(num1)
	fmt.Println(num2)

	on1,on2 := test04(20,30)
	fmt.Println(on1,on2)
	on3,on4 :=test05(50,60)
	fmt.Println(on3,on4)

}
