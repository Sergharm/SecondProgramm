// Команда oop — консольное приложение лабораторной работы №3.
package main

import (
	"os"

	"oop-lab3/internal/app"
)

func main() {
	if len(os.Args) > 1 {
		os.Exit(app.RunCommand(os.Args[1:], os.Stdout, os.Stderr))
	}
	app.Run(os.Stdin, os.Stdout)
}
