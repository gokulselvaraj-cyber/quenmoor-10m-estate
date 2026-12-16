// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarinedepot

import (
	"math"
)

// ApacMarineDepot is the persisted shape of a apac marine depot.
type ApacMarineDepot struct {
	DepotNo string `json:"depotNo" db:"depot_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Priority int `json:"priority" db:"priority"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Remarks string `json:"remarks" db:"remarks"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsApacMarineDepotWithinTolerance extracts apac marine depot ahead of the audit cut-off.
func IsApacMarineDepotWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacMarineDepotWithinLimit extracts apac marine depot once the treaty year rolls over.
func IsApacMarineDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacMarineDepotWithinAppetite reconciles apac marine depot ahead of the audit cut-off.
func IsApacMarineDepotWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacMarineDepotWithinAppetite2 reconciles apac marine depot before it reaches the ledger.
func IsApacMarineDepotWithinAppetite2(amount float64, ceiling float64) bool {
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

