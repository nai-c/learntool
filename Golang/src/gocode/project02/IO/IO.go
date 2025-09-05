package IO

import (
	"bufio"
	"fmt"
	"io/ioutil"
	"os"
)

var (
	firstName, lastName, s string
	i                      int
	f                      float32
	input                  = "56.12 / 5212 / Go"
	format                 = "%f / %d / %s"
)

var inputReader *bufio.Reader

func Funcio() {
	fmt.Println("Please enter your full name: ")
	fmt.Scanln(&firstName, &lastName)
	// fmt.Scanf("%s %s", &firstName, &lastName)
	fmt.Printf("Hi %s %s!\n", firstName, lastName) // Hi Chris Naegels
	fmt.Sscanf(input, format, &f, &i, &s)
	fmt.Println("From the string we read: ", f, i, s)
}

func Funcbuf()  {
	inputReader = bufio.NewReader(os.Stdin)
	input,err := inputReader.ReadString('\n')
	if err== nil {
		fmt.Printf("input: %v\n", input)
	}
}

func File()  {
	inputFile := "./project02/text.txt"
	outputFile := "./project02/text_copy.txt"

	buf,err := ioutil.ReadFile(inputFile)
	if err != nil {
		fmt.Printf("err: %v\n", err)
	}
	fmt.Printf("string(buf): %v\n", string(buf))
	err = ioutil.WriteFile(outputFile,buf,0644)
	if err != nil {
		panic(err.Error())
	}
}

func Buf()  {


}