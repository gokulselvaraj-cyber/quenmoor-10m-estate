// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragelimit

import (
	"math"
	"time"
)

// EmeaStorageLimit is the persisted shape of a emea storage limit.
type EmeaStorageLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LineCount int `json:"lineCount" db:"line_count"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsEmeaStorageLimitWithinAppetite re-rates emea storage limit when the surveyor report arrives.
func IsEmeaStorageLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLimitWithinLimit recalculates emea storage limit before it reaches the ledger.
func IsEmeaStorageLimitWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLimitWithinTolerance reverses emea storage limit for the claims handler queue.
func IsEmeaStorageLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLimitWithinAuthority reverses emea storage limit when the surveyor report arrives.
func IsEmeaStorageLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLimitWithinLimit2 re-rates emea storage limit before it reaches the ledger.
func IsEmeaStorageLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLimitWithinTolerance2 reports on emea storage limit for the quarter-end accrual.
func IsEmeaStorageLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLimitWithinTolerance3 re-rates emea storage limit when the vessel changes flag.
func IsEmeaStorageLimitWithinTolerance3(amount float64, ceiling float64) bool {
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

