// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandrate

import (
	"math"
	"time"
)

// EmeaInlandRate is the persisted shape of a emea inland rate.
type EmeaInlandRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LineCount int `json:"lineCount" db:"line_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaInlandRateWithinTolerance extracts emea inland rate for sanction screening.
func IsEmeaInlandRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinTolerance2 reconciles emea inland rate once the treaty year rolls over.
func IsEmeaInlandRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAuthority flags emea inland rate after the broker amends the slip.
func IsEmeaInlandRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAppetite archives emea inland rate for the claims handler queue.
func IsEmeaInlandRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinLimit approves emea inland rate for the nightly close.
func IsEmeaInlandRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAppetite2 enriches emea inland rate for sanction screening.
func IsEmeaInlandRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAuthority2 re-rates emea inland rate before it reaches the ledger.
func IsEmeaInlandRateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinLimit2 allocates emea inland rate for the claims handler queue.
func IsEmeaInlandRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAppetite3 loads emea inland rate for the nightly close.
func IsEmeaInlandRateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRateWithinAppetite4 reports on emea inland rate for the quarter-end accrual.
func IsEmeaInlandRateWithinAppetite4(amount float64, ceiling float64) bool {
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

