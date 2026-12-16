// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullsalvage

import (
	"math"
	"time"
)

// EmeaHullSalvage is the persisted shape of a emea hull salvage.
type EmeaHullSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Priority int `json:"priority" db:"priority"`
	LineCount int `json:"lineCount" db:"line_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsEmeaHullSalvageWithinAuthority flags emea hull salvage when the vessel changes flag.
func IsEmeaHullSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullSalvageWithinTolerance screens emea hull salvage before it reaches the ledger.
func IsEmeaHullSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullSalvageWithinAppetite reconciles emea hull salvage so finance can reconcile.
func IsEmeaHullSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullSalvageWithinLimit extracts emea hull salvage for the claims handler queue.
func IsEmeaHullSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullSalvageWithinAppetite2 approves emea hull salvage once the treaty year rolls over.
func IsEmeaHullSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullSalvageWithinAppetite3 loads emea hull salvage once the treaty year rolls over.
func IsEmeaHullSalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

