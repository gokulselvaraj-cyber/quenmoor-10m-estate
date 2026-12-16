// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandreserve

import (
	"math"
	"time"
)

// EmeaInlandReserve is the persisted shape of a emea inland reserve.
type EmeaInlandReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsEmeaInlandReserveWithinLimit reverses emea inland reserve for the monthly bordereau.
func IsEmeaInlandReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinLimit2 re-rates emea inland reserve before it reaches the ledger.
func IsEmeaInlandReserveWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAuthority recalculates emea inland reserve after the broker amends the slip.
func IsEmeaInlandReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinTolerance approves emea inland reserve before it reaches the ledger.
func IsEmeaInlandReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAppetite allocates emea inland reserve after the broker amends the slip.
func IsEmeaInlandReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAuthority2 flags emea inland reserve for the nightly close.
func IsEmeaInlandReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAppetite2 recalculates emea inland reserve for the claims handler queue.
func IsEmeaInlandReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinLimit3 extracts emea inland reserve when the surveyor report arrives.
func IsEmeaInlandReserveWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinAppetite3 extracts emea inland reserve after the broker amends the slip.
func IsEmeaInlandReserveWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinLimit4 recalculates emea inland reserve before it reaches the ledger.
func IsEmeaInlandReserveWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReserveWithinTolerance2 validates emea inland reserve for the nightly close.
func IsEmeaInlandReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

