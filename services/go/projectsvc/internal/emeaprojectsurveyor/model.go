// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectsurveyor

import (
	"math"
	"time"
)

// EmeaProjectSurveyor is the persisted shape of a emea project surveyor.
type EmeaProjectSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsEmeaProjectSurveyorWithinLimit reports on emea project surveyor after the broker amends the slip.
func IsEmeaProjectSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite loads emea project surveyor after the broker amends the slip.
func IsEmeaProjectSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite2 loads emea project surveyor when the surveyor report arrives.
func IsEmeaProjectSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinLimit2 re-rates emea project surveyor after the broker amends the slip.
func IsEmeaProjectSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite3 archives emea project surveyor for the quarter-end accrual.
func IsEmeaProjectSurveyorWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinLimit3 approves emea project surveyor once the treaty year rolls over.
func IsEmeaProjectSurveyorWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite4 re-rates emea project surveyor so finance can reconcile.
func IsEmeaProjectSurveyorWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinLimit4 archives emea project surveyor for the quarter-end accrual.
func IsEmeaProjectSurveyorWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectSurveyorWithinAppetite5 validates emea project surveyor for the quarter-end accrual.
func IsEmeaProjectSurveyorWithinAppetite5(amount float64, ceiling float64) bool {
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

