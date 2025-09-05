package main

import (
	"fmt"
	"strconv"
	"strings"
)

func main() {
	str := "golang你好"
	fmt.Println(len(str))
	//字符串遍历
	for i,value := range str{
		fmt.Printf("index: %d,value :%c\n",i,value)
	}
	r := []rune(str)
	for i:=0;i<len(r);i++{
		fmt.Printf("%c \n",r[i])
	}

	//string -> int
	num1,_ := strconv.Atoi("666")
	fmt.Println(num1)

	str1 := strconv.Itoa(40)
	fmt.Println(str1)

	count :=strings.Count("golangandjava","ga")
	fmt.Println(count)

	flag :=strings.EqualFold("hello","HELLO")
	fmt.Println(flag)

	fmt.Println("hello"=="HEllo")

	index :=strings.Index("golang","a")
	fmt.Println(index)

	str2 := strings.Replace("goandjavagogo","go","golang",-1)
	fmt.Println(str2)
	str3 := strings.Replace("goandjavagogo","go","golang",1)
	fmt.Println(str3)
	
	arr := strings.Split("go-python-java","-")
	fmt.Println(arr)

	fmt.Println(strings.ToLower("GO"))
	fmt.Println(strings.ToUpper("go"))

	fmt.Println(strings.TrimSpace("    go and java   "))
	fmt.Println(strings.Trim("~go and java~","~"))


}