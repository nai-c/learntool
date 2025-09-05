package Map

import (
	"fmt"
	"sort"
)

var (
    barVal = map[string]int{"alpha": 34, "bravo": 56, "charlie": 23,
                            "delta": 87, "echo": 56, "foxtrot": 12,
                            "golf": 34, "hotel": 16, "indio": 87,
                            "juliet": 65, "kili": 43, "lima": 98}
)

func SortMap() {
	fmt.Println("unsorted: ")
	for k,v := range barVal {
		fmt.Printf("key: %v,Value: %v/",k,v)
	}
	keys := make([]string, len(barVal))
	i := 0
	for k := range barVal {
		keys[i] =k
		i++
	}
	sort.Strings(keys)
	fmt.Println("sorted:")
	for _, v := range keys {
		fmt.Printf("key: %v, value: %v",v,barVal[v])
	}
}

func ExChange()  {
	invMap := make(map[int]string,len(barVal))
	for k,v := range barVal {
		invMap[v] = k
	}
	fmt.Println("inverted: ")
	for k,v := range invMap {
		fmt.Println("key:",k,"value:",v)
	}

}