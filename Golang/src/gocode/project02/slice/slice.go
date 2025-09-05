package slice

import (
	_ "bytes"
	"fmt"
	"sort"
)

func Append(slice, data []byte) []byte {
    // 获取当前切片的长度和容量
    length := len(slice)
    capacity := cap(slice)

    // 计算新的长度和所需的容量
    newLength := length + len(data)
    if newLength > capacity {
        // 如果新长度超过了当前容量，需要扩容
        newCapacity := newLength
        if newCapacity < 2*capacity {
            // 扩容策略：如果新容量小于当前容量的两倍，则容量翻倍
            newCapacity = 2 * capacity
        }

        // 创建新的切片，并拷贝数据
        newSlice := make([]byte, newLength, newCapacity)
        copy(newSlice, slice)
        slice = newSlice
    }

    // 将数据追加到切片末尾
    slice = append(slice, data...)
    return slice
}

func Createslice()  {
	
	//* var slice []type = make([]type,len,cap)  cap可选
	//* make([]int,50,100) <-> new([100]int)[0:50]
	var s1 []int = make([]int, 10)

	for i := 0; i < len(s1); i++ {
		s1[i] = 5*i
	}


	for i,v := range s1 {
		fmt.Println("index:",i,"value:",v)
	}
	fmt.Printf("len(s1): %v\n", len(s1))
	fmt.Printf("cap(s1): %v\n", cap(s1))
}

func Sundry()  {
    sl := []byte{1, 2, 3}
    data := []byte{4, 5, 6}
    sl =Append(sl, data)
    fmt.Println(sl) // 输出 [1 2 3 4 5 6]
	s1 := sl[1:1]
	s2 := sl[1:2]
	fmt.Printf("s1: %v\n", s1)
	fmt.Printf("s2: %v\n", s2)
}


func Copy_append()  {
    slFrom := []int{1, 2, 3}
    slTo := make([]int, 10)

    n := copy(slTo,slFrom)
    fmt.Printf("slTo: %v\n", slTo)
    fmt.Printf("n: %v\n", n)
    
    sl3 := []int{1,2,3}
    sl3 = append(sl3, 4,5,6)
    fmt.Printf("sl3: %v\n", sl3)
}

func ExtendSlice(s []int,factor int)  {
    newlength := len(s) * factor;

    if newlength <= cap(s) {
        fmt.Printf("s: %v\n", s)
    }

    extendslice := s
    for len(extendslice) < newlength{
        extendslice = append(extendslice, s...)
    }

    fmt.Printf("extendslice: %v\n", extendslice)
    sort.Ints(extendslice)
    fmt.Println("sort extendslice: ",extendslice)
}

func InsertStringSlice(slice1 []string, slice2 []string, index int) {
    // // 创建一个新的切片来存放插入后的结果
    // result := make([]string, 0, len(slice1)+len(slice2))

    // // 将 slice1 的前 index 个元素添加到结果切片中
    // result = append(result, slice1[:index]...)

    // // 将 slice2 添加到结果切片中
    // result = append(result, slice2...)

    // // 将 slice1 的剩余部分添加到结果切片中
    // result = append(result, slice1[index:]...)

    result := append(slice1[:index],append(slice2,slice1[index:]...)...)

    fmt.Printf("result: %v\n", result)
}

func RemoveStringSlice(s1 []int,start int,end int)  {
    res  := append(s1[:start+1],s1[end:]...)

    fmt.Printf("res: %v\n", res)
}


func Rune(str string)  {
    runes := []rune(str)

	for index, char := range runes {
		fmt.Printf("索引：%d，字符：%c\n", index, char)
	}
}

func Changechar()  {
    s := "hello"
    c := []byte(s)
    c[0] = 'c'
    s2 := string(c)
    fmt.Printf("s2: %v\n", s2)
}







