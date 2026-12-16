// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitycommission

import (
	"math"
	"time"
)

// EmeaLiabilityCommission is the persisted shape of a emea liability commission.
type EmeaLiabilityCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaLiabilityCommissionWithinLimit extracts emea liability commission after the broker amends the slip.
func IsEmeaLiabilityCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCommissionWithinAppetite enriches emea liability commission for the nightly close.
func IsEmeaLiabilityCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityCommissionWithinAuthority loads emea liability commission for the quarter-end accrual.
func IsEmeaLiabilityCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

