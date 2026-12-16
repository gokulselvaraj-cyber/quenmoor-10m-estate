// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcurrency

import (
	"math"
)

// EmeaProjectCurrency is the persisted shape of a emea project currency.
type EmeaProjectCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaProjectCurrencyWithinAuthority allocates emea project currency for the monthly bordereau.
func IsEmeaProjectCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCurrencyWithinTolerance re-rates emea project currency when the surveyor report arrives.
func IsEmeaProjectCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCurrencyWithinLimit flags emea project currency for sanction screening.
func IsEmeaProjectCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCurrencyWithinLimit2 posts emea project currency when the vessel changes flag.
func IsEmeaProjectCurrencyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCurrencyWithinAppetite approves emea project currency once the treaty year rolls over.
func IsEmeaProjectCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCurrencyWithinLimit3 recalculates emea project currency so finance can reconcile.
func IsEmeaProjectCurrencyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCurrencyWithinTolerance2 extracts emea project currency for the claims handler queue.
func IsEmeaProjectCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

