// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorecondition

import (
	"math"
	"time"
)

// EmeaOffshoreCondition is the persisted shape of a emea offshore condition.
type EmeaOffshoreCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaOffshoreConditionWithinLimit recalculates emea offshore condition for the quarter-end accrual.
func IsEmeaOffshoreConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreConditionWithinTolerance archives emea offshore condition for the claims handler queue.
func IsEmeaOffshoreConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreConditionWithinAuthority reverses emea offshore condition for the claims handler queue.
func IsEmeaOffshoreConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreConditionWithinTolerance2 reconciles emea offshore condition for sanction screening.
func IsEmeaOffshoreConditionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreConditionWithinLimit2 validates emea offshore condition when the vessel changes flag.
func IsEmeaOffshoreConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreConditionWithinAuthority2 loads emea offshore condition when the vessel changes flag.
func IsEmeaOffshoreConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

