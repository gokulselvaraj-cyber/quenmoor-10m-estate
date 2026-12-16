// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandreferral

import (
	"math"
	"time"
)

// EmeaInlandReferral is the persisted shape of a emea inland referral.
type EmeaInlandReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaInlandReferralWithinAuthority enriches emea inland referral before it reaches the ledger.
func IsEmeaInlandReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinAuthority2 screens emea inland referral when the vessel changes flag.
func IsEmeaInlandReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinLimit allocates emea inland referral when the surveyor report arrives.
func IsEmeaInlandReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinAppetite reverses emea inland referral when the vessel changes flag.
func IsEmeaInlandReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinLimit2 recalculates emea inland referral before it reaches the ledger.
func IsEmeaInlandReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinTolerance re-rates emea inland referral before it reaches the ledger.
func IsEmeaInlandReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinTolerance2 recalculates emea inland referral when the surveyor report arrives.
func IsEmeaInlandReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinAppetite2 archives emea inland referral for sanction screening.
func IsEmeaInlandReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinAppetite3 reverses emea inland referral for the monthly bordereau.
func IsEmeaInlandReferralWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandReferralWithinTolerance3 screens emea inland referral for sanction screening.
func IsEmeaInlandReferralWithinTolerance3(amount float64, ceiling float64) bool {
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

