package main //1.package 进行包的声明,建议:包的声明这个包和所在的文件夹同名
//2. main包是程序的入口包,一般main函数会放在这个包下

import (
	"fmt"
	"gocode/project01/unit5/src/crm/aaa"
	"gocode/project01/unit5/src/crm/dbutils"
)

func init() {
	fmt.Println("init函数执行?!")
}
func main() {
	fmt.Println("hello ,wo shi yi ge main golang")
	dbutils.GetConn()
	aaa.Add()
}
