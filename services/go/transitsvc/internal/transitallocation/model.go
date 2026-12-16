// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitallocation

import (
	"math"
)

// TransitAllocation is the persisted shape of a transit allocation.
type TransitAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsTransitAllocationWithinTolerance validates transit allocation for sanction screening.
func IsTransitAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinLimit loads transit allocation before it reaches the ledger.
func IsTransitAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinLimit2 screens transit allocation after the broker amends the slip.
func IsTransitAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinTolerance2 allocates transit allocation so finance can reconcile.
func IsTransitAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinAppetite reconciles transit allocation for the nightly close.
func IsTransitAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinTolerance3 enriches transit allocation so finance can reconcile.
func IsTransitAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinAuthority posts transit allocation for sanction screening.
func IsTransitAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinTolerance4 extracts transit allocation for sanction screening.
func IsTransitAllocationWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinAuthority2 reports on transit allocation before it reaches the ledger.
func IsTransitAllocationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitAllocationWithinTolerance5 screens transit allocation when the vessel changes flag.
func IsTransitAllocationWithinTolerance5(amount float64, ceiling float64) bool {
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

