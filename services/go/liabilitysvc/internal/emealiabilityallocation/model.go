// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityallocation

import (
	"math"
)

// EmeaLiabilityAllocation is the persisted shape of a emea liability allocation.
type EmeaLiabilityAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	LineCount int `json:"lineCount" db:"line_count"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
}

// IsEmeaLiabilityAllocationWithinAppetite recalculates emea liability allocation for the nightly close.
func IsEmeaLiabilityAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAllocationWithinTolerance enriches emea liability allocation before it reaches the ledger.
func IsEmeaLiabilityAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAllocationWithinLimit screens emea liability allocation when the surveyor report arrives.
func IsEmeaLiabilityAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAllocationWithinAppetite2 approves emea liability allocation when the vessel changes flag.
func IsEmeaLiabilityAllocationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAllocationWithinAuthority loads emea liability allocation so finance can reconcile.
func IsEmeaLiabilityAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityAllocationWithinTolerance2 recalculates emea liability allocation before it reaches the ledger.
func IsEmeaLiabilityAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

