package main

import (
	"fmt"
	"time"
)

func main() {
	now :=time.Now()

	fmt.Printf("%v~~~ type: %T\n",now,now)


	fmt.Printf("year: %v \n",now.Year())
	fmt.Printf("month: %v \n",now.Month())
	fmt.Printf("day: %v \n",now.Day())
	fmt.Printf("hour: %v \n",now.Hour())
	fmt.Printf("minute: %v \n",now.Minute())
	fmt.Printf("second: %v \n",now.Second())
	
	fmt.Println("---------------")

	fmt.Printf("year month day:%d-%d-%d\n",now.Year(),now.Month(),now.Day())

	datestr:=fmt.Sprintf("year month day:%d-%d-%d\n",now.Year(),now.Month(),now.Day())
	fmt.Println(datestr)

	datestr2 :=now.Format("2006/01/02 15/04/05")

	fmt.Println(datestr2)


}