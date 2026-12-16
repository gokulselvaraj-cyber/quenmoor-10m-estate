// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorereferral

import (
	"math"
	"time"
)

// EmeaOffshoreReferral is the persisted shape of a emea offshore referral.
type EmeaOffshoreReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaOffshoreReferralWithinTolerance reports on emea offshore referral for sanction screening.
func IsEmeaOffshoreReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReferralWithinLimit reconciles emea offshore referral once the treaty year rolls over.
func IsEmeaOffshoreReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReferralWithinAppetite reconciles emea offshore referral once the treaty year rolls over.
func IsEmeaOffshoreReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReferralWithinLimit2 recalculates emea offshore referral for sanction screening.
func IsEmeaOffshoreReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReferralWithinAppetite2 flags emea offshore referral for the nightly close.
func IsEmeaOffshoreReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreReferralWithinAppetite3 loads emea offshore referral for the monthly bordereau.
func IsEmeaOffshoreReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

