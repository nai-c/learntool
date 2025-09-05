package main

import (
	"fmt"
	"time"
)

// func sendData(ch chan string) {
// 	for {
// 		var name string
// 		fmt.Scanln(&name)
// 		ch <- name
// 	}
// }

// func getData(ch chan string) {
// 	for {
// 		input := <-ch
// 		fmt.Printf("input: %v\n", input)
// 	}
// }

// func pump(ch chan int) {
// 	for i := 0; ; i++ {
// 		ch <- i
// 	}
// }
// func suck(ch chan int) {
// 	for {
// 		fmt.Println(<-ch)
// 	}
// }


// func main() {
	// ch := make(chan string)
	// go sendData(ch)
	// go getData(ch)
	// time.Sleep(15 * time.Second)
	// ch := make(chan int)
	// go pump(ch)
	// go suck(ch)
	// fmt.Println(<-ch)
	// time.Sleep(10*time.Second)
// }
func main() {
    ch1 := make(chan int)
    ch2 := make(chan int)
    go pump1(ch1)
    go pump2(ch2)
    go suck(ch1, ch2)
    time.Sleep(1e9)
}
func pump1(ch chan int) {
    for i := 0; ; i++ {
        ch <- i * 2
    }
}
func pump2(ch chan int) {
    for i := 0; ; i++ {
        ch <- i + 5
    }
}
func suck(ch1, ch2 chan int) {
    for {
        select {
        case v := <-ch1:
            fmt.Printf("Received on channel 1: %d\n", v)
        case v := <-ch2:
            fmt.Printf("Received on channel 2: %d\n", v)
        }
    }
}
