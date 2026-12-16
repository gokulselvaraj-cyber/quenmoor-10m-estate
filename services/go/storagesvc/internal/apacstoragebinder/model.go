// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragebinder

import (
	"math"
	"time"
)

// ApacStorageBinder is the persisted shape of a apac storage binder.
type ApacStorageBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsApacStorageBinderWithinLimit archives apac storage binder ahead of the audit cut-off.
func IsApacStorageBinderWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinLimit2 posts apac storage binder for the claims handler queue.
func IsApacStorageBinderWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinAppetite re-rates apac storage binder before it reaches the ledger.
func IsApacStorageBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinAuthority reports on apac storage binder for sanction screening.
func IsApacStorageBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinAuthority2 enriches apac storage binder when the surveyor report arrives.
func IsApacStorageBinderWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinAppetite2 loads apac storage binder so finance can reconcile.
func IsApacStorageBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinAuthority3 approves apac storage binder for the quarter-end accrual.
func IsApacStorageBinderWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacStorageBinderWithinAppetite3 extracts apac storage binder when the surveyor report arrives.
func IsApacStorageBinderWithinAppetite3(amount float64, ceiling float64) bool {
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

