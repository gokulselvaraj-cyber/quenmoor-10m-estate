// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullallocation

import (
	"math"
	"time"
)

// HullAllocation is the persisted shape of a hull allocation.
type HullAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsHullAllocationWithinLimit enriches hull allocation for the claims handler queue.
func IsHullAllocationWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsHullAllocationWithinAuthority reverses hull allocation for the quarter-end accrual.
func IsHullAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullAllocationWithinTolerance re-rates hull allocation after the broker amends the slip.
func IsHullAllocationWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsHullAllocationWithinLimit2 allocates hull allocation for sanction screening.
func IsHullAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullAllocationWithinAppetite archives hull allocation before it reaches the ledger.
func IsHullAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsHullAllocationWithinLimit3 screens hull allocation before it reaches the ledger.
func IsHullAllocationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsHullAllocationWithinAppetite2 screens hull allocation once the treaty year rolls over.
func IsHullAllocationWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

