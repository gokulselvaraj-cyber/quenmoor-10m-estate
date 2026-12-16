// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectlimit

import (
	"math"
	"time"
)

// EmeaProjectLimit is the persisted shape of a emea project limit.
type EmeaProjectLimit struct {
	LimitNo string `json:"limitNo" db:"limit_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaProjectLimitWithinAuthority extracts emea project limit for the quarter-end accrual.
func IsEmeaProjectLimitWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinLimit allocates emea project limit for the quarter-end accrual.
func IsEmeaProjectLimitWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinAuthority2 reports on emea project limit for the monthly bordereau.
func IsEmeaProjectLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinAppetite reconciles emea project limit once the treaty year rolls over.
func IsEmeaProjectLimitWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinTolerance recalculates emea project limit for sanction screening.
func IsEmeaProjectLimitWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinAppetite2 reconciles emea project limit for sanction screening.
func IsEmeaProjectLimitWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinLimit2 approves emea project limit for the nightly close.
func IsEmeaProjectLimitWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectLimitWithinAppetite3 reverses emea project limit for sanction screening.
func IsEmeaProjectLimitWithinAppetite3(amount float64, ceiling float64) bool {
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

