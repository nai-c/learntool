package dbutils

import "fmt"

var Age int
var Sex string
var Name string

func init()  {
	fmt.Println("test init")
	Age = 18
	Sex = "fg"
	Name = "lisi"
}

func GetConn(){
	fmt.Println("你好 这个是db getconn")
}