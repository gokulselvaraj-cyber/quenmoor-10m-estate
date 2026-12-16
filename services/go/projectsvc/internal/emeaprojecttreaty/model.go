// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojecttreaty

import (
	"math"
	"time"
)

// EmeaProjectTreaty is the persisted shape of a emea project treaty.
type EmeaProjectTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LineCount int `json:"lineCount" db:"line_count"`
}

// IsEmeaProjectTreatyWithinLimit recalculates emea project treaty when the surveyor report arrives.
func IsEmeaProjectTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTreatyWithinLimit2 enriches emea project treaty when the vessel changes flag.
func IsEmeaProjectTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTreatyWithinLimit3 extracts emea project treaty so finance can reconcile.
func IsEmeaProjectTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTreatyWithinAppetite loads emea project treaty for the quarter-end accrual.
func IsEmeaProjectTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTreatyWithinTolerance reconciles emea project treaty when the vessel changes flag.
func IsEmeaProjectTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectTreatyWithinAppetite2 reports on emea project treaty after the broker amends the slip.
func IsEmeaProjectTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

