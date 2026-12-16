// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectwarranty

import (
	"math"
	"time"
)

// EmeaProjectWarranty is the persisted shape of a emea project warranty.
type EmeaProjectWarranty struct {
	WarrantyNo string `json:"warrantyNo" db:"warranty_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
}

// IsEmeaProjectWarrantyWithinLimit validates emea project warranty after the broker amends the slip.
func IsEmeaProjectWarrantyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinLimit2 loads emea project warranty for the nightly close.
func IsEmeaProjectWarrantyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinTolerance flags emea project warranty once the treaty year rolls over.
func IsEmeaProjectWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinTolerance2 enriches emea project warranty so finance can reconcile.
func IsEmeaProjectWarrantyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectWarrantyWithinTolerance3 recalculates emea project warranty for the quarter-end accrual.
func IsEmeaProjectWarrantyWithinTolerance3(amount float64, ceiling float64) bool {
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

