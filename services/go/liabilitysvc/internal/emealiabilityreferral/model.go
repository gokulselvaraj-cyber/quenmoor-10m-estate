// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityreferral

import (
	"math"
	"time"
)

// EmeaLiabilityReferral is the persisted shape of a emea liability referral.
type EmeaLiabilityReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaLiabilityReferralWithinAuthority approves emea liability referral when the vessel changes flag.
func IsEmeaLiabilityReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityReferralWithinLimit enriches emea liability referral for the claims handler queue.
func IsEmeaLiabilityReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityReferralWithinAuthority2 posts emea liability referral for the claims handler queue.
func IsEmeaLiabilityReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityReferralWithinAuthority3 validates emea liability referral before it reaches the ledger.
func IsEmeaLiabilityReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityReferralWithinTolerance extracts emea liability referral for sanction screening.
func IsEmeaLiabilityReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityReferralWithinAuthority4 extracts emea liability referral when the vessel changes flag.
func IsEmeaLiabilityReferralWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityReferralWithinLimit2 loads emea liability referral when the vessel changes flag.
func IsEmeaLiabilityReferralWithinLimit2(amount float64, ceiling float64) bool {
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

