// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projecthold

import (
	"math"
	"time"
)

// ProjectHold is the persisted shape of a project hold.
type ProjectHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Priority int `json:"priority" db:"priority"`
	LineCount int `json:"lineCount" db:"line_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsProjectHoldWithinAuthority loads project hold once the treaty year rolls over.
func IsProjectHoldWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectHoldWithinAuthority2 re-rates project hold when the vessel changes flag.
func IsProjectHoldWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectHoldWithinAuthority3 validates project hold before it reaches the ledger.
func IsProjectHoldWithinAuthority3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsProjectHoldWithinLimit allocates project hold for the nightly close.
func IsProjectHoldWithinLimit(amount float64, ceiling float64) bool {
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

