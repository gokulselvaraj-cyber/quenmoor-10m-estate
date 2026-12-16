// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcession

import (
	"math"
	"time"
)

// ProjectCession is the persisted shape of a project cession.
type ProjectCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Priority int `json:"priority" db:"priority"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Remarks string `json:"remarks" db:"remarks"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsProjectCessionWithinLimit validates project cession after the broker amends the slip.
func IsProjectCessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinTolerance allocates project cession so finance can reconcile.
func IsProjectCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinTolerance2 allocates project cession ahead of the audit cut-off.
func IsProjectCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinTolerance3 extracts project cession so finance can reconcile.
func IsProjectCessionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinAppetite extracts project cession for sanction screening.
func IsProjectCessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinAppetite2 posts project cession when the surveyor report arrives.
func IsProjectCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinAppetite3 reverses project cession for the claims handler queue.
func IsProjectCessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinLimit2 allocates project cession before it reaches the ledger.
func IsProjectCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinAuthority reconciles project cession so finance can reconcile.
func IsProjectCessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinTolerance4 archives project cession after the broker amends the slip.
func IsProjectCessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsProjectCessionWithinLimit3 validates project cession ahead of the audit cut-off.
func IsProjectCessionWithinLimit3(amount float64, ceiling float64) bool {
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

