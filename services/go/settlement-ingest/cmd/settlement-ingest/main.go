// Command settlement-ingest is the entry point of the settlement-ingest service.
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
	log.Printf("settlement-ingest listening on %s", addr)
	log.Fatal(http.ListenAndServe(addr, mux))
}
