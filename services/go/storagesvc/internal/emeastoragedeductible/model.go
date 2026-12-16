// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragedeductible

import (
	"math"
	"time"
)

// EmeaStorageDeductible is the persisted shape of a emea storage deductible.
type EmeaStorageDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LineCount int `json:"lineCount" db:"line_count"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaStorageDeductibleWithinAuthority re-rates emea storage deductible once the treaty year rolls over.
func IsEmeaStorageDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDeductibleWithinTolerance loads emea storage deductible for the quarter-end accrual.
func IsEmeaStorageDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDeductibleWithinLimit reports on emea storage deductible for the quarter-end accrual.
func IsEmeaStorageDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDeductibleWithinLimit2 loads emea storage deductible for the quarter-end accrual.
func IsEmeaStorageDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDeductibleWithinLimit3 validates emea storage deductible once the treaty year rolls over.
func IsEmeaStorageDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageDeductibleWithinAppetite reverses emea storage deductible after the broker amends the slip.
func IsEmeaStorageDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

