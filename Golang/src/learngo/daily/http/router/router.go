package main

import (
	"fmt"
	"io"
	"net/http"
	"os"
	"github.com/julienschmidt/httprouter"
)
func handler(method string,w http.ResponseWriter,r *http.Request)  {
	fmt.Printf("requset method:%s\n",r.Method)
	fmt.Println("request body:")
	io.Copy(os.Stdout,r.Body)
	fmt.Println("")
	// fmt.Fprint(w,"hello boy")
	w.Write([]byte("hello boy,your request method id "+r.Method))
	
}

func get(w http.ResponseWriter,r *http.Request,params httprouter.Params)  {
	var arr []int
	_ = arr[1]
	handler("GET",w,r)
}

func post(w http.ResponseWriter,r *http.Request,params httprouter.Params)  {
	handler("POST",w,r)
}

// func p1(w http.ResponseWriter,r *http.Request,params httprouter.Params)  {
// 	// var a = 0
// 	// _ = 4/a
// 	var arr []int
// 	_ = arr[1]
// }

func main() {
	router := httprouter.New()
	router.GET("/",get)
	router.POST("/",post)

	//restful
	router.POST("/user/:name/:type/*addr",func(w http.ResponseWriter,r *http.Request,p httprouter.Params){
		fmt.Printf("name=%s type=%s addr=%s\n",p.ByName("name"),p.ByName("type"),p.ByName("addr"))
	} )

	//返回静态文件
	router.ServeFiles("/file/*filepath",http.Dir("./static"))
	router.PanicHandler= func(w http.ResponseWriter, r *http.Request, i interface{}) {
		fmt.Fprintf(w,"server panic %v",i)
	}
	http.ListenAndServe(":9999",router)
}