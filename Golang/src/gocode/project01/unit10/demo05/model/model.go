package model


type student struct{
	Name string
}

//工厂模式
func NewStudent(n string) *student{
	return &student{"wenwen"}
}