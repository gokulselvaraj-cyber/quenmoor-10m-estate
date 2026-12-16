// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullreferral

import (
	"math"
	"time"
)

// ApacHullReferral is the persisted shape of a apac hull referral.
type ApacHullReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CountryCode string `json:"countryCode" db:"country_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsApacHullReferralWithinTolerance allocates apac hull referral for the monthly bordereau.
func IsApacHullReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullReferralWithinAuthority recalculates apac hull referral for the monthly bordereau.
func IsApacHullReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacHullReferralWithinLimit recalculates apac hull referral ahead of the audit cut-off.
func IsApacHullReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacHullReferralWithinAppetite screens apac hull referral for sanction screening.
func IsApacHullReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullReferralWithinTolerance2 recalculates apac hull referral once the treaty year rolls over.
func IsApacHullReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacHullReferralWithinAppetite2 reverses apac hull referral after the broker amends the slip.
func IsApacHullReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

