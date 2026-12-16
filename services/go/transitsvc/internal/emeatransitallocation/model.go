// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitallocation

import (
	"math"
)

// EmeaTransitAllocation is the persisted shape of a emea transit allocation.
type EmeaTransitAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaTransitAllocationWithinTolerance reverses emea transit allocation when the surveyor report arrives.
func IsEmeaTransitAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitAllocationWithinTolerance2 re-rates emea transit allocation for sanction screening.
func IsEmeaTransitAllocationWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaTransitAllocationWithinAppetite enriches emea transit allocation for the nightly close.
func IsEmeaTransitAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitAllocationWithinLimit reconciles emea transit allocation for the claims handler queue.
func IsEmeaTransitAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitAllocationWithinTolerance3 allocates emea transit allocation so finance can reconcile.
func IsEmeaTransitAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

