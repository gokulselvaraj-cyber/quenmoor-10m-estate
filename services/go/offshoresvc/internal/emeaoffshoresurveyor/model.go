// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoresurveyor

import (
	"math"
	"time"
)

// EmeaOffshoreSurveyor is the persisted shape of a emea offshore surveyor.
type EmeaOffshoreSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaOffshoreSurveyorWithinAuthority recalculates emea offshore surveyor when the vessel changes flag.
func IsEmeaOffshoreSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinLimit loads emea offshore surveyor for the monthly bordereau.
func IsEmeaOffshoreSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinTolerance approves emea offshore surveyor before it reaches the ledger.
func IsEmeaOffshoreSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinAppetite screens emea offshore surveyor before it reaches the ledger.
func IsEmeaOffshoreSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreSurveyorWithinTolerance2 reconciles emea offshore surveyor so finance can reconcile.
func IsEmeaOffshoreSurveyorWithinTolerance2(amount float64, ceiling float64) bool {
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

