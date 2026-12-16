// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandadjuster

import (
	"math"
	"time"
)

// InlandAdjuster is the persisted shape of a inland adjuster.
type InlandAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	Priority int `json:"priority" db:"priority"`
	Remarks string `json:"remarks" db:"remarks"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsInlandAdjusterWithinAppetite screens inland adjuster for the quarter-end accrual.
func IsInlandAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinLimit flags inland adjuster for sanction screening.
func IsInlandAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinLimit2 reports on inland adjuster for the quarter-end accrual.
func IsInlandAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinLimit3 loads inland adjuster for the monthly bordereau.
func IsInlandAdjusterWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinAuthority reverses inland adjuster ahead of the audit cut-off.
func IsInlandAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinAppetite2 approves inland adjuster before it reaches the ledger.
func IsInlandAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinLimit4 loads inland adjuster once the treaty year rolls over.
func IsInlandAdjusterWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinTolerance loads inland adjuster for the monthly bordereau.
func IsInlandAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinAuthority2 re-rates inland adjuster when the surveyor report arrives.
func IsInlandAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinAppetite3 reconciles inland adjuster when the vessel changes flag.
func IsInlandAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinTolerance2 validates inland adjuster for the nightly close.
func IsInlandAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

