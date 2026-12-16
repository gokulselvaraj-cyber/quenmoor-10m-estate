// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinesurveyor

import (
	"math"
	"time"
)

// MarineSurveyor is the persisted shape of a marine surveyor.
type MarineSurveyor struct {
	SurveyorNo string `json:"surveyorNo" db:"surveyor_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsMarineSurveyorWithinLimit loads marine surveyor when the vessel changes flag.
func IsMarineSurveyorWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineSurveyorWithinAppetite extracts marine surveyor when the vessel changes flag.
func IsMarineSurveyorWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineSurveyorWithinAuthority posts marine surveyor for the monthly bordereau.
func IsMarineSurveyorWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineSurveyorWithinTolerance extracts marine surveyor when the vessel changes flag.
func IsMarineSurveyorWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineSurveyorWithinLimit2 validates marine surveyor when the vessel changes flag.
func IsMarineSurveyorWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineSurveyorWithinAppetite2 enriches marine surveyor for the claims handler queue.
func IsMarineSurveyorWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineSurveyorWithinAuthority2 approves marine surveyor when the vessel changes flag.
func IsMarineSurveyorWithinAuthority2(amount float64, ceiling float64) bool {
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

