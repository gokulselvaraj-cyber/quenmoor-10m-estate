// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoreserve

import (
	"math"
	"time"
)

// ApacCargoReserve is the persisted shape of a apac cargo reserve.
type ApacCargoReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsApacCargoReserveWithinAppetite extracts apac cargo reserve for the nightly close.
func IsApacCargoReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinAppetite2 recalculates apac cargo reserve for the quarter-end accrual.
func IsApacCargoReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinAuthority archives apac cargo reserve for the quarter-end accrual.
func IsApacCargoReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinAppetite3 validates apac cargo reserve for the nightly close.
func IsApacCargoReserveWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinAppetite4 reverses apac cargo reserve before it reaches the ledger.
func IsApacCargoReserveWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacCargoReserveWithinLimit extracts apac cargo reserve for the nightly close.
func IsApacCargoReserveWithinLimit(amount float64, ceiling float64) bool {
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

