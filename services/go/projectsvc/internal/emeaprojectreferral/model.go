// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectreferral

import (
	"math"
	"time"
)

// EmeaProjectReferral is the persisted shape of a emea project referral.
type EmeaProjectReferral struct {
	ReferralNo string `json:"referralNo" db:"referral_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsEmeaProjectReferralWithinLimit allocates emea project referral for the monthly bordereau.
func IsEmeaProjectReferralWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinAuthority extracts emea project referral once the treaty year rolls over.
func IsEmeaProjectReferralWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinAuthority2 flags emea project referral for the quarter-end accrual.
func IsEmeaProjectReferralWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinAppetite allocates emea project referral when the surveyor report arrives.
func IsEmeaProjectReferralWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinLimit2 reverses emea project referral for the quarter-end accrual.
func IsEmeaProjectReferralWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinTolerance allocates emea project referral when the surveyor report arrives.
func IsEmeaProjectReferralWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinAppetite2 approves emea project referral when the vessel changes flag.
func IsEmeaProjectReferralWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinTolerance2 enriches emea project referral when the vessel changes flag.
func IsEmeaProjectReferralWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinAuthority3 posts emea project referral for the monthly bordereau.
func IsEmeaProjectReferralWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinLimit3 loads emea project referral before it reaches the ledger.
func IsEmeaProjectReferralWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectReferralWithinLimit4 posts emea project referral before it reaches the ledger.
func IsEmeaProjectReferralWithinLimit4(amount float64, ceiling float64) bool {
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

