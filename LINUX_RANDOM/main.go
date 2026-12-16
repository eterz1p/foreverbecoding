package main

import (
	"fmt"
)

type eter interface {
	eter_get() byte
}

type Counter struct {
	value byte
}

func (c Counter) eter_get() byte {
	return c.value
}

func main() {
	fmt.Println("Hello, world!")
}
