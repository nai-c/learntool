package main

import (
	"fmt"
	"sync"
)

var wg sync.WaitGroup  //只定义 不赋值

func main() {
	wg.Add(5)	//协程开始加1
	for i := 1; i <= 5; i++ {
		// wg.Add(1)
		go func (n int)  {
			defer wg.Done()	//协程执行完成-1
			fmt.Println(n)
		}(i)
	}
	//主线程一直阻塞,什么时候wg为0了,就停止
	wg.Wait()
}