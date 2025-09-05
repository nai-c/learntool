package main

import (
	"crypto/md5"
	"fmt"
	"io"
	"log"
	"net/http"
	"os"
	"strconv"
	"strings"
	"text/template"
	"time"
)

func sayhelloName(w http.ResponseWriter,r *http.Request)  {
	r.ParseForm();
	fmt.Println(r.Form)
	fmt.Printf("r.URL.Path: %v\n", r.URL.Path)
	fmt.Printf("r.URL.Scheme: %v\n", r.URL.Scheme)
	fmt.Printf("r.Form[\"url_log\"]: %v\n", r.Form["url_log"])
	for k,v := range r.Form {
		fmt.Printf("key: %v\n", k)
		fmt.Printf("strings.Join(v, \"\"): %v\n", strings.Join(v, ""))
	}
	fmt.Fprintf(w,"Hello go web")

}

func login(w http.ResponseWriter,r *http.Request)  {
	fmt.Println("method:",r.Method)

	if r.Method == "GET"{
		crutime := time.Now().Unix()
		h := md5.New()
		io.WriteString(h,strconv.FormatInt(crutime,10))
		token := fmt.Sprintf("%x",h.Sum(nil))

		t,_ := template.ParseFiles("./web/login.gtpl")
		t.Execute(w,token)
	}else {
		r.ParseForm()
		token := r.Form.Get("token")
		if token != ""{

		}else {

		}
		fmt.Printf("username length: %v\n", r.Form["username"][0])
		fmt.Println("username:",template.HTMLEscapeString(r.Form.Get("username")))
		fmt.Println("password:",template.HTMLEscapeString(r.Form.Get("password")))
		template.HTMLEscape(w,[]byte(r.Form.Get("username")))
		// fmt.Printf("r.Form[\"username\"]: %v\n", r.Form["username"])
		// fmt.Printf("r.Form[\"password\"]: %v\n", r.Form["password"])
	}
	
}

func upload(w http.ResponseWriter,r *http.Request)  {
	fmt.Println("method: ",r.Method)
	if r.Method == "GET"{
		crutime := time.Now().Unix()
		h := md5.New()
		io.WriteString(h,strconv.FormatInt(crutime,10))
		token := fmt.Sprintf("%x",h.Sum(nil))

		t,_ := template.ParseFiles("./web/upload.html")
		t.Execute(w,token)
	}else {
		r.ParseMultipartForm(32<<20)
		file,handler,err := r.FormFile("uploadfile")
		if err!= nil {
			fmt.Printf("err: %v\n", err)
			return
		}
		defer file.Close()
		fmt.Fprintf(w,"%v",handler.Header)
		f, err := os.OpenFile("./web/test/"+handler.Filename, os.O_WRONLY|os.O_CREATE, 0666)
		if err != nil {
			fmt.Printf("err: %v\n", err)
			return
		}
		defer f.Close()
		io.Copy(f,file)

	}
	
}

func main() {
	// http.HandleFunc("/",sayhelloName)
	// http.HandleFunc("/login",login)
	http.HandleFunc("/upload", upload)
	err := http.ListenAndServe(":9999",nil)
	if err != nil {
		log.Fatal("ListenAndServer: ",err)
	}
}