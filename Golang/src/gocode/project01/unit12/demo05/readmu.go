package main

import (
	"fmt"
	"sync"
	"time"
)


var wg sync.WaitGroup
var lock sync.RWMutex


func read()  {
	defer wg.Done()
	lock.RLock()
	fmt.Println("start read data")
	time.Sleep(time.Second)
	fmt.Println("read data success")
	lock.RUnlock()
}

func write()  {
	defer wg.Done()
	lock.Lock()
	fmt.Println("start change data")
	time.Sleep(time.Second *10)
	fmt.Println("change data success")
	lock.Unlock()
}

func main() {
	wg.Add(6)
	for i := 0; i < 5; i++ {
		go read()
	}
	
	go write()

	wg.Wait()
}