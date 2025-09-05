package main

import (
	"fmt"
	"os"
)

func main() {
	//打开文件
	file,err := os.Open("./project01/unit11/test.txt")

	if err != nil {
		fmt.Println("open error,error infomation: ",err)
	}

	fmt.Println("file = ",*file)

	err = file.Close()
	if err !=nil {
		fmt.Println("close error")
	}
}