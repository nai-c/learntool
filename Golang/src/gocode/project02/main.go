package main

import (
	_"fmt"
	_"gocode/project02/IO"
	"gocode/project02/errore"
	// "database/sql"
	_"github.com/go-sql-driver/mysql"
	// "gocode/project02/Map"
	// "gocode/project02/Struct"
	// "gocode/project02/slice"
)

func main()  {
	errore.ErrorS()
	errore.Protect()
}



//* IO
// func main()  {
// 	// IO.Funcio()
// 	// IO.Funcbuf()
// 	IO.File()
// }

// func checkErr(err error) {
// 	if err != nil {
// 		fmt.Printf("err: %v\n", err)
// 	}
// }

//* MYSQL
// func main() {
// 	// // 设置最大闲置连接数
// 	// db.SetConnMaxIdleTime(10)
// 	// // 设置最大打开连接数
// 	// db.SetMaxOpenConns(100)
// 	db, err := sql.Open("mysql", "root:123456@tcp(127.0.0.1:3306)/test?charset=utf8")
// 	checkErr(err)
// 	//插入数据
// 	stmt, err := db.Prepare("insert userinfo set username=?,departname=?,created=?")
// 	checkErr(err)

// 	res, err := stmt.Exec("astaxie", "研发部门", "2023-12-06")
// 	checkErr(err)

// 	id, err := res.LastInsertId()
// 	checkErr(err)

// 	fmt.Printf("id: %v\n", id)
// 	//更新数据
// 	stmt, err = db.Prepare("update userinfo set username=? where uid=?")
// 	checkErr(err)

// 	res, err = stmt.Exec("astaxieupdata", id)
// 	checkErr(err)

// 	affect, err := res.RowsAffected()
// 	checkErr(err)

// 	fmt.Printf("affect: %v\n", affect)

// 	//查询数据
// 	rows, err := db.Query("SELECT * FROM userinfo")
// 	checkErr(err)
// 	for rows.Next() {
// 		var uid int
// 		var username string
// 		var department string
// 		var created string
// 		err = rows.Scan(&uid, &username, &department, &created)
// 		checkErr(err)
// 		fmt.Println(uid)
// 		fmt.Println(username)
// 		fmt.Println(department)
// 		fmt.Println(created)
// 	}

// 	//删除数据
// 	stmt, err = db.Prepare("delete from userinfo where uid=?")
// 	checkErr(err)
// 	res, err = stmt.Exec(id)
// 	checkErr(err)
// 	affect, err = res.RowsAffected()
// 	checkErr(err)
// 	fmt.Println(affect)

// 	defer db.Close()

// }

//* struct
// func main()  {
// 	fmt.Println("\033[30m---------------------------------------")
// 	var p *Struct.Person = Struct.NewPerson("wang","yanpeng")
// 	fmt.Printf("p: %v\n", p)
//  	fmt.Println("\033[31m---------------------------------------")
// 	fmt.Printf("p.Firstname(): %v\n", p.Firstname())
// 	fmt.Printf("p.Lastname(): %v\n", p.Lastname())
//  	fmt.Println("\033[32m---------------------------------------")
// 	p.SetFirstname("li")
// 	p.SetLastname("niuniu")
// 	fmt.Printf("p: %v\n", p)
//  	fmt.Println("\033[33m---------------------------------------")
// 	p.Cout()
// }

//* slice
// func main() {

// 	fmt.Println("\033[30m---------------------------------------")
// 	s.Createslice();
// 	fmt.Println("\033[31m---------------------------------------")
// 	s.Sundry();
// 	fmt.Println("\033[32m---------------------------------------")
// 	s.Copy_append();
// 	fmt.Println("\033[33m---------------------------------------")
// 	s.ExtendSlice([]int{1,2,3,4,5,6},6)
// 	fmt.Println("\033[34m---------------------------------------")
// 	s.InsertStringSlice([]string{"a","b","c"},[]string{"d","e","f"},1)
// 	fmt.Println("\033[35m---------------------------------------")
// 	s.RemoveStringSlice([]int{1,2,3,4,5,6,7},2,5)
// 	fmt.Println("\033[36m---------------------------------------")
// 	s.Rune("我是你爸爸")
// 	fmt.Println("\033[37m---------------------------------------")
// 	s.Changechar()
// 	fmt.Println("\033[30m---------------------------------------")
// 	m.SortMap()
// 	fmt.Println("\033[31m---------------------------------------")
// 	m.ExChange()
// }
