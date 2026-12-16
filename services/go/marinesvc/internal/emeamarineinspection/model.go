// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinspection

import (
	"math"
)

// EmeaMarineInspection is the persisted shape of a emea marine inspection.
type EmeaMarineInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaMarineInspectionWithinTolerance posts emea marine inspection after the broker amends the slip.
func IsEmeaMarineInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInspectionWithinLimit extracts emea marine inspection for the claims handler queue.
func IsEmeaMarineInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInspectionWithinLimit2 reverses emea marine inspection so finance can reconcile.
func IsEmeaMarineInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInspectionWithinAuthority posts emea marine inspection once the treaty year rolls over.
func IsEmeaMarineInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInspectionWithinAppetite posts emea marine inspection before it reaches the ledger.
func IsEmeaMarineInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInspectionWithinTolerance2 recalculates emea marine inspection when the vessel changes flag.
func IsEmeaMarineInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInspectionWithinAppetite2 allocates emea marine inspection ahead of the audit cut-off.
func IsEmeaMarineInspectionWithinAppetite2(amount float64, ceiling float64) bool {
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

