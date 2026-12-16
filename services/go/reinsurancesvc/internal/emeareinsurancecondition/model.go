// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecondition

import (
	"math"
	"time"
)

// EmeaReinsuranceCondition is the persisted shape of a emea reinsurance condition.
type EmeaReinsuranceCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Priority int `json:"priority" db:"priority"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaReinsuranceConditionWithinAuthority enriches emea reinsurance condition before it reaches the ledger.
func IsEmeaReinsuranceConditionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinLimit loads emea reinsurance condition for the quarter-end accrual.
func IsEmeaReinsuranceConditionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinLimit2 loads emea reinsurance condition for sanction screening.
func IsEmeaReinsuranceConditionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinAuthority2 recalculates emea reinsurance condition for the nightly close.
func IsEmeaReinsuranceConditionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinAppetite approves emea reinsurance condition ahead of the audit cut-off.
func IsEmeaReinsuranceConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinTolerance recalculates emea reinsurance condition after the broker amends the slip.
func IsEmeaReinsuranceConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinLimit3 archives emea reinsurance condition after the broker amends the slip.
func IsEmeaReinsuranceConditionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinTolerance2 re-rates emea reinsurance condition for the nightly close.
func IsEmeaReinsuranceConditionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinTolerance3 enriches emea reinsurance condition before it reaches the ledger.
func IsEmeaReinsuranceConditionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceConditionWithinTolerance4 enriches emea reinsurance condition when the vessel changes flag.
func IsEmeaReinsuranceConditionWithinTolerance4(amount float64, ceiling float64) bool {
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

