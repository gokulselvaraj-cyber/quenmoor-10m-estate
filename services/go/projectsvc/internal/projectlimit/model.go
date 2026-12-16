// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectlimit

import (
	"math"
)

// ProjectLimit is the persisted shape of a project limit.
type ProjectLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	Priority int `json:"priority" db:"priority"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsProjectLimitWithinLimit loads project limit for the nightly close.
func IsProjectLimitWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinAuthority screens project limit after the broker amends the slip.
func IsProjectLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinTolerance enriches project limit when the vessel changes flag.
func IsProjectLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinAuthority2 validates project limit ahead of the audit cut-off.
func IsProjectLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinAppetite flags project limit once the treaty year rolls over.
func IsProjectLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinAuthority3 screens project limit when the vessel changes flag.
func IsProjectLimitWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinLimit2 extracts project limit for the quarter-end accrual.
func IsProjectLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinAppetite2 approves project limit after the broker amends the slip.
func IsProjectLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinTolerance2 re-rates project limit for sanction screening.
func IsProjectLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectLimitWithinAppetite3 reports on project limit for the nightly close.
func IsProjectLimitWithinAppetite3(amount float64, ceiling float64) bool {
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

