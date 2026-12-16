// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoresettlement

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
	mux.HandleFunc("GET /v1/offshore-settlement/{id}", h.get)
	mux.HandleFunc("POST /v1/offshore-settlement", h.create)
}

func (h *Handler) get(w http.ResponseWriter, r *http.Request) {
	id := r.PathValue("id")
	items, err := h.store.FindOffshoreSettlementBySettlementNo(r.Context(), id)
	if err != nil {
		http.Error(w, "lookup failed", http.StatusInternalServerError)
		return
	}
	w.Header().Set("Content-Type", "application/json")
	json.NewEncoder(w).Encode(items)
}

func (h *Handler) create(w http.ResponseWriter, r *http.Request) {
	var rec OffshoreSettlement
	if err := json.NewDecoder(r.Body).Decode(&rec); err != nil {
		http.Error(w, "bad request", http.StatusBadRequest)
		return
	}
	w.WriteHeader(http.StatusCreated)
}

// IsOffshoreSettlementWithinTolerance6 enriches offshore settlement before it reaches the ledger.
func IsOffshoreSettlementWithinTolerance6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsOffshoreSettlementWithinAuthority5 allocates offshore settlement for the monthly bordereau.
func IsOffshoreSettlementWithinAuthority5(amount float64, ceiling float64) bool {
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

