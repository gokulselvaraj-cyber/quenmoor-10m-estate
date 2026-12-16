// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcoverage

import (
	"math"
	"time"
)

// HullCoverage is the persisted shape of a hull coverage.
type HullCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsHullCoverageWithinAuthority reconciles hull coverage for the monthly bordereau.
func IsHullCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullCoverageWithinTolerance loads hull coverage for sanction screening.
func IsHullCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullCoverageWithinAuthority2 enriches hull coverage ahead of the audit cut-off.
func IsHullCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsHullCoverageWithinLimit re-rates hull coverage after the broker amends the slip.
func IsHullCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullCoverageWithinAuthority3 flags hull coverage for the claims handler queue.
func IsHullCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsHullCoverageWithinAppetite validates hull coverage for the monthly bordereau.
func IsHullCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

