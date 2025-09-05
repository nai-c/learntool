package main

import (
	"fmt"
	"log"
	_"runtime"
	"time"
)

//*... 可变长参数

func greet(prefix string, who ...string) {
	fmt.Printf("%v say:", prefix)
	fmt.Printf("I need ")
	for _, v := range who {
		fmt.Printf("%v ", v)
	}
	fmt.Println()
}

func min(s ...int) int {
	min := s[0]
	for _, v := range s {
		if min > v {
			min = v
		}
	}
	return min
}

func sum(a []int) int {
	// where()
	start := time.Now()
	s := 0
	for i := 0; i < len(a); i++ {
		s +=a[i]
	}
	end := time.Now()
	
	interval := end.Sub(start)
	fmt.Printf("this function spend time : %v\n", interval)
	return s
}


// var where = func ()  {
// 	_,file,line,_ := runtime.Caller(1)
// 	log.Printf("%s:%d",file,line)
	
// }




func main() {
	log.SetFlags(log.Llongfile)
	log.Print("")
	var where = log.Print

	where()
	greet("wang meng", "paper", "pen", "cat")
	fmt.Println(min(1, 0, 5, 3, -1))
	x := []int{7,952,1,5,5,4,12,3,0}
	//* 传入切片要 x...
	fmt.Printf("x: %v\n", min(x...))

	var arr = [5]int{0,1,2,3,4}
	s := sum(arr[:])
	fmt.Printf("s: %v\n", s)
}
