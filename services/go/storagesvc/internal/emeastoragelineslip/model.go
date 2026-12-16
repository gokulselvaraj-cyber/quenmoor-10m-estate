// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragelineslip

import (
	"math"
	"time"
)

// EmeaStorageLineslip is the persisted shape of a emea storage lineslip.
type EmeaStorageLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Remarks string `json:"remarks" db:"remarks"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsEmeaStorageLineslipWithinAppetite validates emea storage lineslip for the claims handler queue.
func IsEmeaStorageLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLineslipWithinTolerance enriches emea storage lineslip for the quarter-end accrual.
func IsEmeaStorageLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLineslipWithinLimit flags emea storage lineslip ahead of the audit cut-off.
func IsEmeaStorageLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLineslipWithinAppetite2 approves emea storage lineslip ahead of the audit cut-off.
func IsEmeaStorageLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLineslipWithinAppetite3 loads emea storage lineslip so finance can reconcile.
func IsEmeaStorageLineslipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLineslipWithinAppetite4 screens emea storage lineslip for the claims handler queue.
func IsEmeaStorageLineslipWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLineslipWithinTolerance2 recalculates emea storage lineslip when the surveyor report arrives.
func IsEmeaStorageLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageLineslipWithinAppetite5 reconciles emea storage lineslip for the claims handler queue.
func IsEmeaStorageLineslipWithinAppetite5(amount float64, ceiling float64) bool {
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

