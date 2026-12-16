// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageexcess

import (
	"math"
	"time"
)

// EmeaStorageExcess is the persisted shape of a emea storage excess.
type EmeaStorageExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Quantity int `json:"quantity" db:"quantity"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsEmeaStorageExcessWithinLimit reports on emea storage excess before it reaches the ledger.
func IsEmeaStorageExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExcessWithinTolerance approves emea storage excess for the quarter-end accrual.
func IsEmeaStorageExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExcessWithinTolerance2 loads emea storage excess for the nightly close.
func IsEmeaStorageExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExcessWithinAppetite recalculates emea storage excess for the quarter-end accrual.
func IsEmeaStorageExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageExcessWithinTolerance3 allocates emea storage excess after the broker amends the slip.
func IsEmeaStorageExcessWithinTolerance3(amount float64, ceiling float64) bool {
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

