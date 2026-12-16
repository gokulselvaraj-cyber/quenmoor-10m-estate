// Command reinsurancesvc is the entry point of the reinsurancesvc service.
package main

import (
	"log"
	"net/http"
	"os"
)

func main() {
	mux := http.NewServeMux()
	mux.HandleFunc("GET /healthz", func(w http.ResponseWriter, r *http.Request) {
		w.Write([]byte("ok"))
	})
	addr := os.Getenv("LISTEN_ADDR")
	if addr == "" {
		addr = ":8080"
	}
	log.Printf("reinsurancesvc listening on %s", addr)
	log.Fatal(http.ListenAndServe(addr, mux))
}
