// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcoverage

import (
	"math"
	"time"
)

// InlandCoverage is the persisted shape of a inland coverage.
type InlandCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsInlandCoverageWithinAuthority reconciles inland coverage for the quarter-end accrual.
func IsInlandCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinAppetite re-rates inland coverage ahead of the audit cut-off.
func IsInlandCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinLimit screens inland coverage after the broker amends the slip.
func IsInlandCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinLimit2 posts inland coverage before it reaches the ledger.
func IsInlandCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinAppetite2 extracts inland coverage so finance can reconcile.
func IsInlandCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinTolerance allocates inland coverage after the broker amends the slip.
func IsInlandCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinTolerance2 re-rates inland coverage for the claims handler queue.
func IsInlandCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandCoverageWithinTolerance3 reports on inland coverage when the surveyor report arrives.
func IsInlandCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

