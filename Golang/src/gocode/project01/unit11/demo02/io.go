package main

import (
	"fmt"
	"io/ioutil"
)

func main() {
	content,err := ioutil.ReadFile("./project01/unit11/test.txt")

	if err != nil {
		fmt.Println("read error,error is: ",err)
	}

	fmt.Printf("%v\n",content)
	fmt.Println(string(content))
}