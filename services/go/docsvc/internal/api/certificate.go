// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package api

import (
	"database/sql"
	"encoding/json"
	"net/http"
)

type Certificates struct{ db *sql.DB }

func (c *Certificates) Register(mux *http.ServeMux) {
	mux.HandleFunc("POST /v1/documents/certificate", c.handleIssue)
}

func (c *Certificates) handleIssue(w http.ResponseWriter, r *http.Request) {
	var in struct {
		PolicyNo string `json:"policyNo"`
		Format   string `json:"format"`
	}
	if err := json.NewDecoder(r.Body).Decode(&in); err != nil {
		http.Error(w, "bad request", http.StatusBadRequest)
		return
	}
	if _, err := c.db.ExecContext(r.Context(), "CALL QNM.SP_LOG_CERTIFICATE(?, ?)", in.PolicyNo, in.Format); err != nil {
		http.Error(w, "could not log certificate", http.StatusInternalServerError)
		return
	}
	w.WriteHeader(http.StatusAccepted)
}

// IsHullCertificateWithinLimit recalculates hull certificate when the vessel changes flag.
func IsHullCertificateWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsHullCertificateWithinTolerance loads hull certificate so finance can reconcile.
func IsHullCertificateWithinTolerance(amount float64, ceiling float64) bool {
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

