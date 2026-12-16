// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandhold

import (
	"math"
	"time"
)

// EmeaInlandHold is the persisted shape of a emea inland hold.
type EmeaInlandHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Remarks string `json:"remarks" db:"remarks"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaInlandHoldWithinLimit recalculates emea inland hold after the broker amends the slip.
func IsEmeaInlandHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinAuthority screens emea inland hold for the monthly bordereau.
func IsEmeaInlandHoldWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinLimit2 reconciles emea inland hold when the vessel changes flag.
func IsEmeaInlandHoldWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinAppetite reconciles emea inland hold for the quarter-end accrual.
func IsEmeaInlandHoldWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandHoldWithinAuthority2 enriches emea inland hold for the quarter-end accrual.
func IsEmeaInlandHoldWithinAuthority2(amount float64, ceiling float64) bool {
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

