// Команда oop — консольное приложение лабораторной работы №3.
package main

import (
	"os"

	"oop-lab3/internal/app"
)

func main() {
	app.Run(os.Stdin, os.Stdout)
}
