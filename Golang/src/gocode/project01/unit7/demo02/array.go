package main

import "fmt"

func main() {
	var scores [5]int

	for i:=0;i<len(scores);i++{
		fmt.Printf("第%d个学生的成绩:",i+1)
		fmt.Scanln(&scores[i])
	}
	for k, v := range scores {
		fmt.Printf("第%d个学生的成绩:%v",k+1,v)
	}
}