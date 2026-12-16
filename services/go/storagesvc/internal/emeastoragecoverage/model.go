// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecoverage

import (
	"math"
	"time"
)

// EmeaStorageCoverage is the persisted shape of a emea storage coverage.
type EmeaStorageCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaStorageCoverageWithinAuthority allocates emea storage coverage when the surveyor report arrives.
func IsEmeaStorageCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinTolerance allocates emea storage coverage once the treaty year rolls over.
func IsEmeaStorageCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinTolerance2 validates emea storage coverage for the quarter-end accrual.
func IsEmeaStorageCoverageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinTolerance3 validates emea storage coverage when the vessel changes flag.
func IsEmeaStorageCoverageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinLimit reverses emea storage coverage once the treaty year rolls over.
func IsEmeaStorageCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinAuthority2 posts emea storage coverage before it reaches the ledger.
func IsEmeaStorageCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinAuthority3 reconciles emea storage coverage once the treaty year rolls over.
func IsEmeaStorageCoverageWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinLimit2 extracts emea storage coverage when the vessel changes flag.
func IsEmeaStorageCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinAppetite reports on emea storage coverage for the nightly close.
func IsEmeaStorageCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinAuthority4 reports on emea storage coverage when the vessel changes flag.
func IsEmeaStorageCoverageWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCoverageWithinAppetite2 allocates emea storage coverage after the broker amends the slip.
func IsEmeaStorageCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

