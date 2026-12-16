// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecondition

import (
	"math"
	"time"
)

// EmeaMarineCondition is the persisted shape of a emea marine condition.
type EmeaMarineCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Priority int `json:"priority" db:"priority"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaMarineConditionWithinTolerance screens emea marine condition when the vessel changes flag.
func IsEmeaMarineConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineConditionWithinAppetite reconciles emea marine condition after the broker amends the slip.
func IsEmeaMarineConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineConditionWithinAuthority approves emea marine condition for the monthly bordereau.
func IsEmeaMarineConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineConditionWithinAppetite2 flags emea marine condition when the vessel changes flag.
func IsEmeaMarineConditionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineConditionWithinAppetite3 flags emea marine condition so finance can reconcile.
func IsEmeaMarineConditionWithinAppetite3(amount float64, ceiling float64) bool {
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

