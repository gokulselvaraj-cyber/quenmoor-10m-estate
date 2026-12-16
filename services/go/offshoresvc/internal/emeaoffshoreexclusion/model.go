// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreexclusion

import (
	"math"
)

// EmeaOffshoreExclusion is the persisted shape of a emea offshore exclusion.
type EmeaOffshoreExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Priority int `json:"priority" db:"priority"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaOffshoreExclusionWithinLimit allocates emea offshore exclusion for the nightly close.
func IsEmeaOffshoreExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinLimit2 loads emea offshore exclusion after the broker amends the slip.
func IsEmeaOffshoreExclusionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAppetite reverses emea offshore exclusion for the claims handler queue.
func IsEmeaOffshoreExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinLimit3 validates emea offshore exclusion when the surveyor report arrives.
func IsEmeaOffshoreExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAuthority loads emea offshore exclusion for the nightly close.
func IsEmeaOffshoreExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinTolerance allocates emea offshore exclusion after the broker amends the slip.
func IsEmeaOffshoreExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAppetite2 posts emea offshore exclusion before it reaches the ledger.
func IsEmeaOffshoreExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinLimit4 reconciles emea offshore exclusion for the claims handler queue.
func IsEmeaOffshoreExclusionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinLimit5 loads emea offshore exclusion when the vessel changes flag.
func IsEmeaOffshoreExclusionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreExclusionWithinAuthority2 enriches emea offshore exclusion for the claims handler queue.
func IsEmeaOffshoreExclusionWithinAuthority2(amount float64, ceiling float64) bool {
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

