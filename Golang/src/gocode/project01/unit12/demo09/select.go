package main

import (
	"fmt"
	"time"
)

func main() {

	var intchan chan int = make(chan int, 1)
	go func() {
		time.Sleep(time.Second * 5)
		intchan <- 10
	}()

	stringchan := make(chan string, 1)
	go func() {
		time.Sleep(time.Second * 12)
		stringchan <- "niubi"
	}()

	// fmt.Println(<-intchan) //取数据是阻塞

	select {
	case v := <-intchan:
		fmt.Printf("intchan: %v\n", v)
	case v := <-stringchan:
		fmt.Printf("stringchan: %v\n", v)
	// default:
	// 	fmt.Println("fangzhi select zuse")
	}

}
