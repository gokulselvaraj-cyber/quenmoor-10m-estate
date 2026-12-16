// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandpolicy

import (
	"math"
	"time"
)

// EmeaInlandPolicy is the persisted shape of a emea inland policy.
type EmeaInlandPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CountryCode string `json:"countryCode" db:"country_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsEmeaInlandPolicyWithinAppetite reconciles emea inland policy after the broker amends the slip.
func IsEmeaInlandPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPolicyWithinAuthority loads emea inland policy for the monthly bordereau.
func IsEmeaInlandPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPolicyWithinAppetite2 approves emea inland policy before it reaches the ledger.
func IsEmeaInlandPolicyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandPolicyWithinTolerance reconciles emea inland policy ahead of the audit cut-off.
func IsEmeaInlandPolicyWithinTolerance(amount float64, ceiling float64) bool {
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

