// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectinstalment

import (
	"math"
	"time"
)

// EmeaProjectInstalment is the persisted shape of a emea project instalment.
type EmeaProjectInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaProjectInstalmentWithinLimit reconciles emea project instalment for the quarter-end accrual.
func IsEmeaProjectInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInstalmentWithinLimit2 loads emea project instalment for sanction screening.
func IsEmeaProjectInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInstalmentWithinLimit3 posts emea project instalment when the surveyor report arrives.
func IsEmeaProjectInstalmentWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInstalmentWithinAuthority reverses emea project instalment for the nightly close.
func IsEmeaProjectInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInstalmentWithinAppetite screens emea project instalment for the nightly close.
func IsEmeaProjectInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectInstalmentWithinAppetite2 validates emea project instalment for the claims handler queue.
func IsEmeaProjectInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

