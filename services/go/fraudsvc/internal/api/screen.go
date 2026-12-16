// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package api

import (
	"database/sql"
	"encoding/json"
	"net/http"
)

type Screener struct{ db *sql.DB }

func NewScreener(db *sql.DB) *Screener { return &Screener{db: db} }

func (s *Screener) Register(mux *http.ServeMux) {
	mux.HandleFunc("POST /v1/screen/claim", s.handleScreen)
}

func (s *Screener) handleScreen(w http.ResponseWriter, r *http.Request) {
	var in struct {
		ClaimNo   string `json:"claimNo"`
		InsuredID string `json:"insuredId"`
	}
	if err := json.NewDecoder(r.Body).Decode(&in); err != nil {
		http.Error(w, "bad request", http.StatusBadRequest)
		return
	}
	var hits int
	err := s.db.QueryRowContext(r.Context(), "SELECT COUNT(*) FROM QNM.FRAUD_WATCHLIST WHERE INSURED_ID = ? AND ACTIVE_FLAG = 'Y'", in.InsuredID).Scan(&hits)
	if err != nil {
		http.Error(w, "screening unavailable", http.StatusServiceUnavailable)
		return
	}
	score := "LOW"
	if hits > 0 {
		score = "HIGH"
	}
	json.NewEncoder(w).Encode(map[string]string{"claimNo": in.ClaimNo, "score": score})
}

// IsInlandPerilWithinAppetite screens inland peril ahead of the audit cut-off.
func IsInlandPerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinAppetite2 extracts inland peril for the nightly close.
func IsInlandPerilWithinAppetite2(amount float64, ceiling float64) bool {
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

