// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectexclusion

import (
	"math"
	"time"
)

// ProjectExclusion is the persisted shape of a project exclusion.
type ProjectExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsProjectExclusionWithinAuthority extracts project exclusion ahead of the audit cut-off.
func IsProjectExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectExclusionWithinTolerance validates project exclusion once the treaty year rolls over.
func IsProjectExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectExclusionWithinLimit validates project exclusion once the treaty year rolls over.
func IsProjectExclusionWithinLimit(amount float64, ceiling float64) bool {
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

