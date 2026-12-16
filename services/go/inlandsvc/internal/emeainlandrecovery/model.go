// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandrecovery

import (
	"math"
	"time"
)

// EmeaInlandRecovery is the persisted shape of a emea inland recovery.
type EmeaInlandRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaInlandRecoveryWithinTolerance flags emea inland recovery for the claims handler queue.
func IsEmeaInlandRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRecoveryWithinLimit loads emea inland recovery for the claims handler queue.
func IsEmeaInlandRecoveryWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRecoveryWithinLimit2 reports on emea inland recovery when the surveyor report arrives.
func IsEmeaInlandRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRecoveryWithinTolerance2 posts emea inland recovery for the claims handler queue.
func IsEmeaInlandRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandRecoveryWithinAuthority reconciles emea inland recovery so finance can reconcile.
func IsEmeaInlandRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

