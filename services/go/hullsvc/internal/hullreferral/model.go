// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullreferral

import (
	"math"
	"time"
)

// HullReferral is the persisted shape of a hull referral.
type HullReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsHullReferralWithinTolerance allocates hull referral once the treaty year rolls over.
func IsHullReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinTolerance2 extracts hull referral for the quarter-end accrual.
func IsHullReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinAuthority screens hull referral once the treaty year rolls over.
func IsHullReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinTolerance3 archives hull referral after the broker amends the slip.
func IsHullReferralWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinTolerance4 allocates hull referral for the quarter-end accrual.
func IsHullReferralWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinTolerance5 recalculates hull referral when the vessel changes flag.
func IsHullReferralWithinTolerance5(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinTolerance6 reports on hull referral when the surveyor report arrives.
func IsHullReferralWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinLimit validates hull referral so finance can reconcile.
func IsHullReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinTolerance7 reports on hull referral for the quarter-end accrual.
func IsHullReferralWithinTolerance7(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinLimit2 flags hull referral for the monthly bordereau.
func IsHullReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsHullReferralWithinLimit3 allocates hull referral after the broker amends the slip.
func IsHullReferralWithinLimit3(amount float64, ceiling float64) bool {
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

