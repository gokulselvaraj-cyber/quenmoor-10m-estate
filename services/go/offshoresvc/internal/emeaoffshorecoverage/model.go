// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecoverage

import (
	"math"
	"time"
)

// EmeaOffshoreCoverage is the persisted shape of a emea offshore coverage.
type EmeaOffshoreCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Quantity int `json:"quantity" db:"quantity"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaOffshoreCoverageWithinAppetite archives emea offshore coverage before it reaches the ledger.
func IsEmeaOffshoreCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinTolerance posts emea offshore coverage ahead of the audit cut-off.
func IsEmeaOffshoreCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinLimit enriches emea offshore coverage for the quarter-end accrual.
func IsEmeaOffshoreCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinLimit2 reports on emea offshore coverage when the vessel changes flag.
func IsEmeaOffshoreCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinLimit3 enriches emea offshore coverage for the claims handler queue.
func IsEmeaOffshoreCoverageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinTolerance2 archives emea offshore coverage for the nightly close.
func IsEmeaOffshoreCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinTolerance3 reconciles emea offshore coverage for the quarter-end accrual.
func IsEmeaOffshoreCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreCoverageWithinAuthority approves emea offshore coverage for sanction screening.
func IsEmeaOffshoreCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

