// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecoverage

import (
	"math"
	"time"
)

// OffshoreCoverage is the persisted shape of a offshore coverage.
type OffshoreCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsOffshoreCoverageWithinAuthority reconciles offshore coverage when the vessel changes flag.
func IsOffshoreCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinTolerance screens offshore coverage before it reaches the ledger.
func IsOffshoreCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinTolerance2 flags offshore coverage when the surveyor report arrives.
func IsOffshoreCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinTolerance3 allocates offshore coverage for the nightly close.
func IsOffshoreCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinTolerance4 validates offshore coverage for the monthly bordereau.
func IsOffshoreCoverageWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinTolerance5 approves offshore coverage for the quarter-end accrual.
func IsOffshoreCoverageWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinAppetite allocates offshore coverage before it reaches the ledger.
func IsOffshoreCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinTolerance6 screens offshore coverage for sanction screening.
func IsOffshoreCoverageWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinAuthority2 reverses offshore coverage when the surveyor report arrives.
func IsOffshoreCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinAppetite2 reconciles offshore coverage when the vessel changes flag.
func IsOffshoreCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreCoverageWithinTolerance7 reverses offshore coverage ahead of the audit cut-off.
func IsOffshoreCoverageWithinTolerance7(amount float64, ceiling float64) bool {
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

