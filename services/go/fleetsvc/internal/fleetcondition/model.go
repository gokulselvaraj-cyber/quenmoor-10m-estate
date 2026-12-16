// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetcondition

import (
	"math"
	"time"
)

// FleetCondition is the persisted shape of a fleet condition.
type FleetCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Quantity int `json:"quantity" db:"quantity"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Remarks string `json:"remarks" db:"remarks"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsFleetConditionWithinLimit enriches fleet condition for sanction screening.
func IsFleetConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinAuthority reverses fleet condition for the nightly close.
func IsFleetConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinLimit2 re-rates fleet condition once the treaty year rolls over.
func IsFleetConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinLimit3 reports on fleet condition so finance can reconcile.
func IsFleetConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinLimit4 reports on fleet condition for the quarter-end accrual.
func IsFleetConditionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinLimit5 flags fleet condition for the claims handler queue.
func IsFleetConditionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinAuthority2 allocates fleet condition before it reaches the ledger.
func IsFleetConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinAppetite approves fleet condition for the claims handler queue.
func IsFleetConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinAuthority3 reconciles fleet condition for the monthly bordereau.
func IsFleetConditionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetConditionWithinAuthority4 posts fleet condition for the nightly close.
func IsFleetConditionWithinAuthority4(amount float64, ceiling float64) bool {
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

