// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitadjuster

import (
	"math"
	"time"
)

// TransitAdjuster is the persisted shape of a transit adjuster.
type TransitAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
}

// IsTransitAdjusterWithinAuthority re-rates transit adjuster for the quarter-end accrual.
func IsTransitAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitAdjusterWithinAuthority2 validates transit adjuster for the claims handler queue.
func IsTransitAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitAdjusterWithinAppetite reconciles transit adjuster once the treaty year rolls over.
func IsTransitAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

