// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcondition

import (
	"math"
	"time"
)

// EmeaProjectCondition is the persisted shape of a emea project condition.
type EmeaProjectCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaProjectConditionWithinAppetite reports on emea project condition for the nightly close.
func IsEmeaProjectConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinLimit screens emea project condition when the surveyor report arrives.
func IsEmeaProjectConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinAppetite2 reverses emea project condition when the vessel changes flag.
func IsEmeaProjectConditionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinAuthority enriches emea project condition for the nightly close.
func IsEmeaProjectConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinLimit2 enriches emea project condition for the monthly bordereau.
func IsEmeaProjectConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinLimit3 reconciles emea project condition for the claims handler queue.
func IsEmeaProjectConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinLimit4 allocates emea project condition once the treaty year rolls over.
func IsEmeaProjectConditionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinAppetite3 screens emea project condition after the broker amends the slip.
func IsEmeaProjectConditionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinLimit5 loads emea project condition so finance can reconcile.
func IsEmeaProjectConditionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectConditionWithinAuthority2 posts emea project condition so finance can reconcile.
func IsEmeaProjectConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

