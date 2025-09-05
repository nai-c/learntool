package main

import (
	"fmt"
	"sync"
	"time"
)

var wg sync.WaitGroup

// write:
func writeData(intchan chan int)  {
	defer wg.Done()
	for i := 1; i <= 10; i++ {
		intchan <- i
		fmt.Println("\033[33mwrite value: ",i)
		time.Sleep(time.Second)
	}
	// channel close
	close(intchan)
}

//read 
func readData(intchan chan int)  {
	defer wg.Done()
	for v := range intchan {
		fmt.Println("\033[34mread value: ",v)
		time.Sleep(time.Second)
	}
}


func main() {
	wg.Add(2)
	intChan := make(chan int,50)

	go writeData(intChan)
	go readData(intChan)

	wg.Wait()
}