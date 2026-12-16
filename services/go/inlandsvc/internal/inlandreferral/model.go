// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandreferral

import (
	"math"
	"time"
)

// InlandReferral is the persisted shape of a inland referral.
type InlandReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsInlandReferralWithinLimit recalculates inland referral when the surveyor report arrives.
func IsInlandReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinTolerance validates inland referral for the quarter-end accrual.
func IsInlandReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinAuthority screens inland referral for sanction screening.
func IsInlandReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinAuthority2 recalculates inland referral ahead of the audit cut-off.
func IsInlandReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinAuthority3 enriches inland referral when the vessel changes flag.
func IsInlandReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinAuthority4 validates inland referral when the vessel changes flag.
func IsInlandReferralWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinAppetite reconciles inland referral when the vessel changes flag.
func IsInlandReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandReferralWithinAppetite2 archives inland referral once the treaty year rolls over.
func IsInlandReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

