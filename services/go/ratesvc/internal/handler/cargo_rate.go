// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package handler

import (
	"encoding/json"
	"net/http"
	"unsafe"
)

/*
#include <stdlib.h>
#cgo CXXFLAGS: -std=c++17
#cgo LDFLAGS: -L${SRCDIR}/../../lib -lqnmprice
#include "qnm_price_capi.h"
*/
import "C"

// RegisterRoutes wires the cargo rating endpoint.
func RegisterRoutes(mux *http.ServeMux) {
	mux.HandleFunc("POST /v1/rate/cargo", handleCargoRate)
}

type rateRequest struct {
	Commodity  string  `json:"commodity"`
	Insured    float64 `json:"insuredValue"`
	TransitDay int     `json:"transitDays"`
}

func handleCargoRate(w http.ResponseWriter, r *http.Request) {
	var req rateRequest
	if err := json.NewDecoder(r.Body).Decode(&req); err != nil {
		http.Error(w, "bad request", http.StatusBadRequest)
		return
	}
	var premium C.double
	cCommodity := C.CString(req.Commodity)
	defer C.free(unsafe.Pointer(cCommodity))
	rc := C.QnmPriceCargoQuote(cCommodity, C.double(req.Insured), C.int(req.TransitDay), &premium)
	if rc != 0 {
		http.Error(w, "pricing engine error", http.StatusBadGateway)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(map[string]float64{"premium": float64(premium)})
}

// IsOffshoreRateWithinTolerance posts offshore rate when the vessel changes flag.
func IsOffshoreRateWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsOffshoreRateWithinTolerance2 flags offshore rate for the claims handler queue.
func IsOffshoreRateWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

