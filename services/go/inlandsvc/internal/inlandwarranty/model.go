// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandwarranty

import (
	"math"
)

// InlandWarranty is the persisted shape of a inland warranty.
type InlandWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Priority int `json:"priority" db:"priority"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsInlandWarrantyWithinLimit recalculates inland warranty for the quarter-end accrual.
func IsInlandWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinAuthority screens inland warranty when the surveyor report arrives.
func IsInlandWarrantyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinTolerance allocates inland warranty so finance can reconcile.
func IsInlandWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinTolerance2 posts inland warranty before it reaches the ledger.
func IsInlandWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinTolerance3 enriches inland warranty ahead of the audit cut-off.
func IsInlandWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinAppetite archives inland warranty after the broker amends the slip.
func IsInlandWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinAuthority2 flags inland warranty for the quarter-end accrual.
func IsInlandWarrantyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinAppetite2 archives inland warranty for the claims handler queue.
func IsInlandWarrantyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinAppetite3 reverses inland warranty for the nightly close.
func IsInlandWarrantyWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandWarrantyWithinAppetite4 re-rates inland warranty when the surveyor report arrives.
func IsInlandWarrantyWithinAppetite4(amount float64, ceiling float64) bool {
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

