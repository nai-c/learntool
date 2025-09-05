package main

import (
	"bufio"
	"fmt"
	"os"
)

func main() {
	file,err := os.OpenFile("./project01/unit11/test.txt",os.O_RDWR|os.O_APPEND |os.O_CREATE,0666)
	
	if err != nil {
		fmt.Println("open error , err :",err)
		return
	}

	defer file.Close()

	writer := bufio.NewWriter(file)
	writer.WriteString("你好,我是你爸爸")

	writer.Flush()

	s := os.FileMode(0666).String()
	fmt.Println(s)

}