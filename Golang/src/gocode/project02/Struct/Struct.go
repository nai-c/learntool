package Struct

import (
	"fmt"
)

type Print interface {
	Cout()
}

type Person struct{//tags
	firstname string
	lastname string	
}

func NewPerson(first string,last string) *Person {
	return &Person{first,last}
}


func (p *Person)Firstname() string {
	return p.firstname;	
}

func (p *Person)SetFirstname(newName string)  {
	p.firstname = newName;
}
func (p *Person)Lastname() string {
	return p.lastname;	
}

func (p *Person)SetLastname(newName string)  {
	p.lastname = newName;
}

func (p *Person)Cout()  {
	fmt.Println("firstname:",p.firstname,"lastname:",p.lastname)	
}