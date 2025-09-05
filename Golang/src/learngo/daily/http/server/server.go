package main

import (
	"fmt"
	"io"
	"net/http"
	"os"
)

func BoyHandler(w http.ResponseWriter,r *http.Request)  {
	io.Copy(os.Stdout,r.Body)
	for k,v := range r.Header{
		fmt.Printf("%s = %v\n",k,v)
	}
	for _,cookie:=range r.Cookies(){
		fmt.Printf("%s = %s",cookie.Name,cookie.Value)
	}
	fmt.Fprintf(w,"hello boy")
}
func GirlHandler(w http.ResponseWriter,r *http.Request)  {
	io.Copy(os.Stdout,r.Body)
	for k,v := range r.Header{
		fmt.Printf("%s = %v\n",k,v)
	}
	fmt.Fprintf(w,"hello girl")
}


func main() {
	//定义路由
	http.HandleFunc("/boy",BoyHandler)
	http.HandleFunc("/girl",GirlHandler)
	//把服务启动
	http.ListenAndServe(":9999",nil)
}