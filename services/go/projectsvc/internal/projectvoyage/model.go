// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectvoyage

import (
	"math"
	"time"
)

// ProjectVoyage is the persisted shape of a project voyage.
type ProjectVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	LineCount int `json:"lineCount" db:"line_count"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsProjectVoyageWithinAppetite extracts project voyage ahead of the audit cut-off.
func IsProjectVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectVoyageWithinAuthority extracts project voyage for the quarter-end accrual.
func IsProjectVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectVoyageWithinTolerance recalculates project voyage for sanction screening.
func IsProjectVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

