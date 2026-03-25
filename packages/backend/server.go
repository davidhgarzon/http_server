package main

import (
	"fmt"
	"net"
)

func main() {
	listener, err := net.Listen("tcp", "localhost:8080")

	if err != nil {
		fmt.Println("Error: ", err)
		return
	}
	// Will execute when everything in the function has executed
	defer listener.Close()

	fmt.Println("Server is listening on port 8080")

	for {
		// accept incoming connection
		conn, err := listener.Accept()

		if err != nil {
			fmt.Println("Error: ", err)
			continue
		}

		// Handle client connection in Goroutine
		go handleClient(conn)
	}
}

func handleClient(conn net.Conn) {
	defer conn.Close()
}
