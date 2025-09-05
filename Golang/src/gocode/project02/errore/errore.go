package errore

import "fmt"
import "log"

func ErrorS()  {
	fmt.Println("Starting the program")
    panic("A severe error occurred: stopping the program!")
}

func Protect() {
    defer func() {
        log.Println("done")
        // Println executes normally even if there is a panic
        if err := recover(); err != nil {
            log.Printf("run time panic: %v", err)
        }
    }()
    log.Println("start")
}