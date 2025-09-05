package main

import (
	"bufio"
	"fmt"
	"io"
	"os"
)

func main() {
	file,err := os.Open("./project01/unit11/test.txt")
	if err != nil {
		fmt.Println("open error,err= ",err)
	}
	defer file.Close()

	reader := bufio.NewReader(file)

	for {
		str,err := reader.ReadString('\n')
		if err == io.EOF{
			break
		}
		fmt.Print(str)
	}
	fmt.Println("---------------------------------")
}