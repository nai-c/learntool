package main

import (
	"fmt"
	"io"
	"net/http"
	"os"
	"strings"
	"time"
)

func get() {
	resp, err := http.Get("http://192.168.31.51:9999")
	if err != nil {
		panic(err)
	}
	defer resp.Body.Close() //一定要关闭 ,否则会协程泄露
	io.Copy(os.Stdout, resp.Body)

	for k, v := range resp.Header {
		fmt.Printf("%s = %v\n", k, v)
	}
	fmt.Printf("resp.Proto: %v\n", resp.Proto)
	fmt.Printf("resp.Status: %v\n", resp.Status)
}

func post() {
	reader := strings.NewReader("hello server")
	resp, err := http.Post("http://192.168.31.51:9999/user/zcy/vip/bj/haidian/qh", "text/plain", reader)
	if err != nil {
		panic(err)
	}
	defer resp.Body.Close() //一定要关闭 ,否则会协程泄露
	io.Copy(os.Stdout, resp.Body)

	for k, v := range resp.Header {
		fmt.Printf("%s = %v\n", k, v)
	}
	fmt.Printf("resp.Proto: %v\n", resp.Proto)
	fmt.Printf("resp.Status: %v\n", resp.Status)
}

func complexHttpRequest() {
	reader := strings.NewReader("hello server")
	if req, err := http.NewRequest("POST", "http://192.168.31.51:9999", reader); err != nil {
		panic(err)
	} else {
		//自定义请示头
		req.Header.Add("User-Agent", "中国")
		req.Header.Add("MyHeaderKey", "MyHeaderValue")
		//自定义cookie
		req.AddCookie(&http.Cookie{
			Name:  "auth",
			Value: "passwd",

			Path:    "/",
			Domain:  "localhost",
			Expires: time.Now().Add(time.Duration(time.Hour)),
		})
		client := &http.Client{
			Timeout: 100 * time.Millisecond,
		}
		if resp, err := client.Do(req); err != nil { //提交http请求
			fmt.Printf("err: %v\n", err)
		} else {
			defer resp.Body.Close()
			io.Copy(os.Stdout, resp.Body)

			for k, v := range resp.Header {
				fmt.Printf("%s = %v\n", k, v)
			}
			fmt.Printf("resp.Proto: %v\n", resp.Proto)
			fmt.Printf("resp.Status: %v\n", resp.Status)
		}
	}
}

func main() {
	// get()
	post()
	complexHttpRequest()
}
