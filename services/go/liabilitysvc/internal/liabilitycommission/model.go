// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitycommission

import (
	"math"
	"time"
)

// LiabilityCommission is the persisted shape of a liability commission.
type LiabilityCommission struct {
	CommissionNo string `json:"commissionNo" db:"commission_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Priority int `json:"priority" db:"priority"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsLiabilityCommissionWithinTolerance reverses liability commission before it reaches the ledger.
func IsLiabilityCommissionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinAuthority allocates liability commission once the treaty year rolls over.
func IsLiabilityCommissionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinTolerance2 flags liability commission when the surveyor report arrives.
func IsLiabilityCommissionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinLimit reports on liability commission before it reaches the ledger.
func IsLiabilityCommissionWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinTolerance3 screens liability commission ahead of the audit cut-off.
func IsLiabilityCommissionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinLimit2 loads liability commission when the vessel changes flag.
func IsLiabilityCommissionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinAuthority2 reverses liability commission for sanction screening.
func IsLiabilityCommissionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinLimit3 loads liability commission once the treaty year rolls over.
func IsLiabilityCommissionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinLimit4 enriches liability commission ahead of the audit cut-off.
func IsLiabilityCommissionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsLiabilityCommissionWithinAppetite posts liability commission for sanction screening.
func IsLiabilityCommissionWithinAppetite(amount float64, ceiling float64) bool {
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

