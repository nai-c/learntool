package main
import "fmt"

type Animal struct{
	Age int
	Weight float32
}


//给Animal绑定方法: 喊叫:
func (an *Animal) Shout()  {
	fmt.Println("I can call")
}

//给Animal绑定方法: 喊叫:
func (an *Animal) ShowInfo()  {
	fmt.Printf("animal age: %v,animal weight: %v\n",an.Age,an.Weight)
}

type Cat struct{
	//为了复用性,体现继承思维,加入匿名结构体
	Animal
}
//对 Cat绑定特有方法
func (c *Cat) tickle()  {
	fmt.Println("I am a cat , i can tickle")
}

func main()  {
	// cat := &Cat{}
	// cat.Animal.Age = 3
	// cat.Animal.Weight = 10.6
	// cat.Animal.Shout()
	// cat.Animal.ShowInfo()
	// cat.tickle()
	cat := &Cat{}
	cat.Age = 3
	cat.Weight = 10.6
	cat.Shout()
	cat.ShowInfo()
	cat.tickle()
}