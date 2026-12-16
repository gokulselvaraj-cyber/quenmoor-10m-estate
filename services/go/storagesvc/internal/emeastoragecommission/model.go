// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecommission

import (
	"math"
	"time"
)

// EmeaStorageCommission is the persisted shape of a emea storage commission.
type EmeaStorageCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	LineCount int `json:"lineCount" db:"line_count"`
	Remarks string `json:"remarks" db:"remarks"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsEmeaStorageCommissionWithinTolerance recalculates emea storage commission for the claims handler queue.
func IsEmeaStorageCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCommissionWithinAppetite archives emea storage commission when the vessel changes flag.
func IsEmeaStorageCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCommissionWithinLimit re-rates emea storage commission before it reaches the ledger.
func IsEmeaStorageCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCommissionWithinLimit2 extracts emea storage commission for the nightly close.
func IsEmeaStorageCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCommissionWithinAuthority extracts emea storage commission for the nightly close.
func IsEmeaStorageCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCommissionWithinAppetite2 reports on emea storage commission for the quarter-end accrual.
func IsEmeaStorageCommissionWithinAppetite2(amount float64, ceiling float64) bool {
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

