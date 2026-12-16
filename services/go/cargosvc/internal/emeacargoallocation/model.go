// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoallocation

import (
	"math"
)

// EmeaCargoAllocation is the persisted shape of a emea cargo allocation.
type EmeaCargoAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsEmeaCargoAllocationWithinLimit reverses emea cargo allocation so finance can reconcile.
func IsEmeaCargoAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAllocationWithinTolerance reverses emea cargo allocation before it reaches the ledger.
func IsEmeaCargoAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAllocationWithinAppetite reverses emea cargo allocation after the broker amends the slip.
func IsEmeaCargoAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAllocationWithinAuthority recalculates emea cargo allocation after the broker amends the slip.
func IsEmeaCargoAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAllocationWithinTolerance2 extracts emea cargo allocation for the monthly bordereau.
func IsEmeaCargoAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAllocationWithinAuthority2 re-rates emea cargo allocation so finance can reconcile.
func IsEmeaCargoAllocationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoAllocationWithinAuthority3 archives emea cargo allocation after the broker amends the slip.
func IsEmeaCargoAllocationWithinAuthority3(amount float64, ceiling float64) bool {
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

