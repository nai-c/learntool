package main

import "fmt"

func main() {
	var scores[5] int
	scores[0]=54
	scores[1]=34
	scores[2]=33
	scores[3]=14
	scores[4]=63

	sum:=0
	for i:=0;i<len(scores);i++{
		sum+=scores[i]
	}
	avg := sum/len(scores)

	fmt.Printf("sum: %v,avg: %v",sum,avg)
}