// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcommission

import (
	"math"
	"time"
)

// EmeaProjectCommission is the persisted shape of a emea project commission.
type EmeaProjectCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaProjectCommissionWithinLimit posts emea project commission for the claims handler queue.
func IsEmeaProjectCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAuthority recalculates emea project commission for the monthly bordereau.
func IsEmeaProjectCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinLimit2 posts emea project commission for the quarter-end accrual.
func IsEmeaProjectCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinLimit3 reconciles emea project commission for the quarter-end accrual.
func IsEmeaProjectCommissionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinLimit4 allocates emea project commission for the monthly bordereau.
func IsEmeaProjectCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinLimit5 reverses emea project commission when the surveyor report arrives.
func IsEmeaProjectCommissionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAuthority2 enriches emea project commission when the surveyor report arrives.
func IsEmeaProjectCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAppetite extracts emea project commission for the quarter-end accrual.
func IsEmeaProjectCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAuthority3 loads emea project commission once the treaty year rolls over.
func IsEmeaProjectCommissionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectCommissionWithinAuthority4 re-rates emea project commission for the nightly close.
func IsEmeaProjectCommissionWithinAuthority4(amount float64, ceiling float64) bool {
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

