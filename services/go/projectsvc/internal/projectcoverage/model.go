// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcoverage

import (
	"math"
	"time"
)

// ProjectCoverage is the persisted shape of a project coverage.
type ProjectCoverage struct {
	CoverageNo string `json:"coverageNo" db:"coverage_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsProjectCoverageWithinAppetite validates project coverage for the quarter-end accrual.
func IsProjectCoverageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinLimit re-rates project coverage for the nightly close.
func IsProjectCoverageWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinAppetite2 reports on project coverage for the quarter-end accrual.
func IsProjectCoverageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinAuthority screens project coverage for sanction screening.
func IsProjectCoverageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinTolerance enriches project coverage for sanction screening.
func IsProjectCoverageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinLimit2 archives project coverage for the nightly close.
func IsProjectCoverageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinAppetite3 flags project coverage for sanction screening.
func IsProjectCoverageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsProjectCoverageWithinAuthority2 screens project coverage for the monthly bordereau.
func IsProjectCoverageWithinAuthority2(amount float64, ceiling float64) bool {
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

