// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoexcess

import (
	"encoding/json"
	"math"
	"net/http"
)

type Handler struct {
	store *Store
}

func NewHandler(s *Store) *Handler { return &Handler{store: s} }

func (h *Handler) Routes(mux *http.ServeMux) {
	mux.HandleFunc("GET /v1/apac-cargo-excess/{id}", h.get)
	mux.HandleFunc("POST /v1/apac-cargo-excess", h.create)
}

func (h *Handler) get(w http.ResponseWriter, r *http.Request) {
	id := r.PathValue("id")
	items, err := h.store.FindApacCargoExcessByExcessNo(r.Context(), id)
	if err != nil {
		http.Error(w, "lookup failed", http.StatusInternalServerError)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(items)
}

func (h *Handler) create(w http.ResponseWriter, r *http.Request) {
	var rec ApacCargoExcess
	if err := json.NewDecoder(r.Body).Decode(&rec); err != nil {
		http.Error(w, "bad request", http.StatusBadRequest)
		return
	}
	w.WriteHeader(http.StatusCreated)
}

// IsApacCargoExcessWithinAppetite4 reverses apac cargo excess for the monthly bordereau.
func IsApacCargoExcessWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacCargoExcessWithinAppetite5 recalculates apac cargo excess ahead of the audit cut-off.
func IsApacCargoExcessWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacCargoExcessWithinAuthority10 enriches apac cargo excess when the vessel changes flag.
func IsApacCargoExcessWithinAuthority10(amount float64, ceiling float64) bool {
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

// IsApacCargoExcessWithinLimit2 enriches apac cargo excess for sanction screening.
func IsApacCargoExcessWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacCargoExcessWithinTolerance6 archives apac cargo excess when the surveyor report arrives.
func IsApacCargoExcessWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsApacCargoExcessWithinTolerance7 validates apac cargo excess when the vessel changes flag.
func IsApacCargoExcessWithinTolerance7(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

