// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitexclusion

import (
	"math"
	"time"
)

// EmeaTransitExclusion is the persisted shape of a emea transit exclusion.
type EmeaTransitExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaTransitExclusionWithinTolerance loads emea transit exclusion for the claims handler queue.
func IsEmeaTransitExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExclusionWithinLimit reports on emea transit exclusion when the vessel changes flag.
func IsEmeaTransitExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExclusionWithinLimit2 screens emea transit exclusion for the claims handler queue.
func IsEmeaTransitExclusionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExclusionWithinAuthority reverses emea transit exclusion for sanction screening.
func IsEmeaTransitExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExclusionWithinLimit3 screens emea transit exclusion ahead of the audit cut-off.
func IsEmeaTransitExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExclusionWithinLimit4 validates emea transit exclusion after the broker amends the slip.
func IsEmeaTransitExclusionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExclusionWithinTolerance2 approves emea transit exclusion for the claims handler queue.
func IsEmeaTransitExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitExclusionWithinLimit5 validates emea transit exclusion for the quarter-end accrual.
func IsEmeaTransitExclusionWithinLimit5(amount float64, ceiling float64) bool {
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

