// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityreferral

import (
	"math"
	"time"
)

// ApacLiabilityReferral is the persisted shape of a apac liability referral.
type ApacLiabilityReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	StatusCode string `json:"statusCode" db:"status_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsApacLiabilityReferralWithinLimit validates apac liability referral once the treaty year rolls over.
func IsApacLiabilityReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReferralWithinLimit2 screens apac liability referral when the vessel changes flag.
func IsApacLiabilityReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReferralWithinAuthority validates apac liability referral once the treaty year rolls over.
func IsApacLiabilityReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReferralWithinAuthority2 recalculates apac liability referral when the vessel changes flag.
func IsApacLiabilityReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReferralWithinAppetite archives apac liability referral for the claims handler queue.
func IsApacLiabilityReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReferralWithinAppetite2 enriches apac liability referral for the claims handler queue.
func IsApacLiabilityReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

