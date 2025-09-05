package main

import (
	"fmt"
	"io/ioutil"
)

func main() {
	file1Path := "./project01/unit11/test.txt"
	file2Path := "./project01/unit11/demo.txt"

	content,err := ioutil.ReadFile(file1Path)
	if err != nil {
		fmt.Println("read error")
		return
	}

	err = ioutil.WriteFile(file2Path,content,0666)
	if err !=nil{
		fmt.Println("writer error")
	}
}