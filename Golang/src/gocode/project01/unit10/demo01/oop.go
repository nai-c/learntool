package main

import "fmt"

// 定义一个老师的结构体,字段,  统一放入结构体管理
type Teacher struct {
	//变量名字大写外界可以访问这个属性
	Name   string
	Age    int
	School string
}

func main() {
	var t1 *Teacher = &Teacher{}
	//t1是指针 ,给这个对象的字段赋值
	t1.Name = "马士兵"  //---->(*t1).Name = "马士兵"
	t1.Age = 45      //---->(*t1).Age = 45
	t1.School = "清华" //---->(*t1).School = "清华"
	fmt.Printf("t1: %v\n", *t1)
}


// func main() {
// 	var t1 *Teacher = new(Teacher)
// 	//t1是指针 ,给这个对象的字段赋值
// 	t1.Name = "马士兵"  //---->(*t1).Name = "马士兵"
// 	t1.Age = 45      //---->(*t1).Age = 45
// 	t1.School = "清华" //---->(*t1).School = "清华"
// 	fmt.Printf("t1: %v\n", t1)
// }

// func main() {
// 	var t1 Teacher = Teacher{"马士兵",45,"清华大学"}
// 	fmt.Printf("t1: %v\n", t1)
// 	fmt.Printf("t1: %v\n", t1)
// 	// t1.Name = "马士兵"
// 	// t1.Age = 45
// 	// t1.School = "清华大学"
// }

// func main() {
// 	var t1 Teacher
// 	fmt.Println(t1)
// 	t1.Name = "马士兵"
// 	t1.Age = 45
// 	t1.School = "清华大学"
// 	fmt.Printf("t1: %v\n", t1)
// }
