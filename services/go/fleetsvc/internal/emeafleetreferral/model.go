// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetreferral

import (
	"math"
	"time"
)

// EmeaFleetReferral is the persisted shape of a emea fleet referral.
type EmeaFleetReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaFleetReferralWithinLimit posts emea fleet referral after the broker amends the slip.
func IsEmeaFleetReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReferralWithinLimit2 recalculates emea fleet referral when the surveyor report arrives.
func IsEmeaFleetReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReferralWithinAuthority flags emea fleet referral for the monthly bordereau.
func IsEmeaFleetReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReferralWithinAppetite extracts emea fleet referral after the broker amends the slip.
func IsEmeaFleetReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReferralWithinAuthority2 validates emea fleet referral when the vessel changes flag.
func IsEmeaFleetReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReferralWithinAppetite2 loads emea fleet referral for sanction screening.
func IsEmeaFleetReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetReferralWithinAuthority3 allocates emea fleet referral when the vessel changes flag.
func IsEmeaFleetReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

