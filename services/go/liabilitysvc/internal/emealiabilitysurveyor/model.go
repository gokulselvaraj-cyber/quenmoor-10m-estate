// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitysurveyor

import (
	"math"
	"time"
)

// EmeaLiabilitySurveyor is the persisted shape of a emea liability surveyor.
type EmeaLiabilitySurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaLiabilitySurveyorWithinAppetite flags emea liability surveyor after the broker amends the slip.
func IsEmeaLiabilitySurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySurveyorWithinAppetite2 loads emea liability surveyor for sanction screening.
func IsEmeaLiabilitySurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySurveyorWithinLimit recalculates emea liability surveyor when the vessel changes flag.
func IsEmeaLiabilitySurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySurveyorWithinAppetite3 archives emea liability surveyor when the surveyor report arrives.
func IsEmeaLiabilitySurveyorWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySurveyorWithinAuthority extracts emea liability surveyor when the vessel changes flag.
func IsEmeaLiabilitySurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilitySurveyorWithinLimit2 allocates emea liability surveyor when the vessel changes flag.
func IsEmeaLiabilitySurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

