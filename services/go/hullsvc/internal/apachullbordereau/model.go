// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullbordereau

import (
	"math"
)

// ApacHullBordereau is the persisted shape of a apac hull bordereau.
type ApacHullBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsApacHullBordereauWithinAppetite enriches apac hull bordereau for the monthly bordereau.
func IsApacHullBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinTolerance recalculates apac hull bordereau before it reaches the ledger.
func IsApacHullBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinLimit approves apac hull bordereau after the broker amends the slip.
func IsApacHullBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinTolerance2 reports on apac hull bordereau once the treaty year rolls over.
func IsApacHullBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacHullBordereauWithinLimit2 extracts apac hull bordereau so finance can reconcile.
func IsApacHullBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

