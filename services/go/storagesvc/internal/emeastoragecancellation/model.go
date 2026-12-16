// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragecancellation

import (
	"math"
	"time"
)

// EmeaStorageCancellation is the persisted shape of a emea storage cancellation.
type EmeaStorageCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaStorageCancellationWithinTolerance approves emea storage cancellation for the nightly close.
func IsEmeaStorageCancellationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCancellationWithinLimit approves emea storage cancellation before it reaches the ledger.
func IsEmeaStorageCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCancellationWithinLimit2 extracts emea storage cancellation when the vessel changes flag.
func IsEmeaStorageCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCancellationWithinAppetite screens emea storage cancellation for the claims handler queue.
func IsEmeaStorageCancellationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCancellationWithinLimit3 validates emea storage cancellation before it reaches the ledger.
func IsEmeaStorageCancellationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCancellationWithinTolerance2 posts emea storage cancellation for the claims handler queue.
func IsEmeaStorageCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageCancellationWithinAuthority posts emea storage cancellation when the surveyor report arrives.
func IsEmeaStorageCancellationWithinAuthority(amount float64, ceiling float64) bool {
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

