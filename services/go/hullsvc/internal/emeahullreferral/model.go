// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullreferral

import (
	"math"
	"time"
)

// EmeaHullReferral is the persisted shape of a emea hull referral.
type EmeaHullReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Priority int `json:"priority" db:"priority"`
	Remarks string `json:"remarks" db:"remarks"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaHullReferralWithinTolerance re-rates emea hull referral for the quarter-end accrual.
func IsEmeaHullReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinLimit enriches emea hull referral when the vessel changes flag.
func IsEmeaHullReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinLimit2 archives emea hull referral before it reaches the ledger.
func IsEmeaHullReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinLimit3 screens emea hull referral once the treaty year rolls over.
func IsEmeaHullReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinAppetite recalculates emea hull referral ahead of the audit cut-off.
func IsEmeaHullReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinAuthority validates emea hull referral ahead of the audit cut-off.
func IsEmeaHullReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinAppetite2 allocates emea hull referral after the broker amends the slip.
func IsEmeaHullReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinAuthority2 extracts emea hull referral for the claims handler queue.
func IsEmeaHullReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaHullReferralWithinTolerance2 extracts emea hull referral ahead of the audit cut-off.
func IsEmeaHullReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

