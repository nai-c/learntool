package main

import "fmt"

func main()  {
	test()
	fmt.Println("-----------")
}



func test() {
	defer func ()  {
		err := recover()
		if err != nil {
			fmt.Println("err catch")
			fmt.Println("err is:",err)
		}
	}()
	num1 := 10
	num2 := 0
	ret := num1/num2

	fmt.Println(ret)
}