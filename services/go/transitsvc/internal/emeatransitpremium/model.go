// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitpremium

import (
	"math"
	"time"
)

// EmeaTransitPremium is the persisted shape of a emea transit premium.
type EmeaTransitPremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaTransitPremiumWithinAuthority approves emea transit premium for the nightly close.
func IsEmeaTransitPremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPremiumWithinLimit flags emea transit premium for sanction screening.
func IsEmeaTransitPremiumWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitPremiumWithinAuthority2 reverses emea transit premium for the nightly close.
func IsEmeaTransitPremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

