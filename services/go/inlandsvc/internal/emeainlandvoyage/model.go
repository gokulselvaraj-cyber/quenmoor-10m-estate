// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandvoyage

import (
	"math"
	"time"
)

// EmeaInlandVoyage is the persisted shape of a emea inland voyage.
type EmeaInlandVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Priority int `json:"priority" db:"priority"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Remarks string `json:"remarks" db:"remarks"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaInlandVoyageWithinTolerance archives emea inland voyage for the quarter-end accrual.
func IsEmeaInlandVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinAppetite extracts emea inland voyage when the vessel changes flag.
func IsEmeaInlandVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinTolerance2 approves emea inland voyage so finance can reconcile.
func IsEmeaInlandVoyageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinTolerance3 loads emea inland voyage once the treaty year rolls over.
func IsEmeaInlandVoyageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinAppetite2 flags emea inland voyage before it reaches the ledger.
func IsEmeaInlandVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinAppetite3 validates emea inland voyage for the claims handler queue.
func IsEmeaInlandVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinTolerance4 screens emea inland voyage before it reaches the ledger.
func IsEmeaInlandVoyageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinTolerance5 flags emea inland voyage for the claims handler queue.
func IsEmeaInlandVoyageWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVoyageWithinAuthority re-rates emea inland voyage for sanction screening.
func IsEmeaInlandVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

