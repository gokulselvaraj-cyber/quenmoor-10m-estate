// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinereferral

import (
	"math"
)

// EmeaMarineReferral is the persisted shape of a emea marine referral.
type EmeaMarineReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaMarineReferralWithinLimit approves emea marine referral for sanction screening.
func IsEmeaMarineReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReferralWithinAuthority reconciles emea marine referral for the nightly close.
func IsEmeaMarineReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReferralWithinTolerance re-rates emea marine referral so finance can reconcile.
func IsEmeaMarineReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineReferralWithinLimit2 re-rates emea marine referral for the monthly bordereau.
func IsEmeaMarineReferralWithinLimit2(amount float64, ceiling float64) bool {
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

