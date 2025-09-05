package main

import "fmt"

func main() {
	// mode 1:
	// 只声明map 不会分配空间
	var a map[int]string = make(map[int]string, 10)
	
	a[20095452] = "张三"
	a[20095453] = "李四"
	a[20095454] = "王五"
	a[20095452] = "主六"
	
	fmt.Println("----------------------------------------")
	fmt.Printf("a: %v\n", a)
	// mode 2:
	b := make(map[int]string)
	b[20095452] = "张三"
	b[20095453] = "李四"
	fmt.Printf("b: %v\n", b)
	
	fmt.Println("----------------------------------------")
	//mode 3:
	c := map[int]string{
		2009:"张三",
		20010:"李四",
	}
	c[2012] = "王五"
	fmt.Printf("c: %v\n", c)
	
	v,f := c[2009]
	if f {
		fmt.Printf("v: %v\n", v)
	}
	
	for k, v2 := range c {
		fmt.Println("key:",k,"value: ",v2)
	}
	
	fmt.Println("----------------------------------------")
	
	cla := make(map[string]map[int]string)
	cla["class1"] = make(map[int]string,3)
	cla["class1"][2009] = "张三"
	cla["class1"][2010] = "丽丽"
	cla["class1"][2011] = "露露"
	
	cla["class2"] = make(map[int]string,3)
	cla["class2"][2009] = "小明"
	cla["class2"][2010] = "小龙"
	cla["class2"][2011] = "小飞"

	for k1, v1 := range cla {
		fmt.Printf("班级: %v\n", k1)
		for k2, v2 := range v1 {
			fmt.Println("学号: ",k2,"姓名: ",v2)
		}
	}
}