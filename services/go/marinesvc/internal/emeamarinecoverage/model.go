// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecoverage

import (
	"math"
	"time"
)

// EmeaMarineCoverage is the persisted shape of a emea marine coverage.
type EmeaMarineCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Priority int `json:"priority" db:"priority"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsEmeaMarineCoverageWithinTolerance flags emea marine coverage for sanction screening.
func IsEmeaMarineCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinTolerance2 reverses emea marine coverage for the quarter-end accrual.
func IsEmeaMarineCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAppetite allocates emea marine coverage ahead of the audit cut-off.
func IsEmeaMarineCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAppetite2 loads emea marine coverage when the surveyor report arrives.
func IsEmeaMarineCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinTolerance3 archives emea marine coverage for the nightly close.
func IsEmeaMarineCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAuthority loads emea marine coverage for the quarter-end accrual.
func IsEmeaMarineCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinAppetite3 allocates emea marine coverage so finance can reconcile.
func IsEmeaMarineCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineCoverageWithinLimit posts emea marine coverage once the treaty year rolls over.
func IsEmeaMarineCoverageWithinLimit(amount float64, ceiling float64) bool {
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

