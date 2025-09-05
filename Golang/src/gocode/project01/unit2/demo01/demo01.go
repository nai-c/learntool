package main //声明文件所在的包,每个go文件必须有归属的包

import "fmt" //引入程序中需要的包,为了使用包下的函数  Println

func main() {
	//1.变量的声明
	//2. 变量的赋值
	var age  = 18
	//3. 变量的使用
	fmt.Println("age = ", age)
	var age2 int = 19
	fmt.Println("age2 = ",age2)
}
