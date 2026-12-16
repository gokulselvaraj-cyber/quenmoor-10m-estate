// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachulldeductible

import (
	"math"
)

// ApacHullDeductible is the persisted shape of a apac hull deductible.
type ApacHullDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	HullRef string `json:"hullRef" db:"hull_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsApacHullDeductibleWithinAuthority extracts apac hull deductible for the nightly close.
func IsApacHullDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinAppetite archives apac hull deductible for the monthly bordereau.
func IsApacHullDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinAppetite2 validates apac hull deductible for the quarter-end accrual.
func IsApacHullDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinLimit reverses apac hull deductible when the vessel changes flag.
func IsApacHullDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinTolerance approves apac hull deductible for the quarter-end accrual.
func IsApacHullDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinLimit2 enriches apac hull deductible for the quarter-end accrual.
func IsApacHullDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinLimit3 approves apac hull deductible for the claims handler queue.
func IsApacHullDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinAppetite3 allocates apac hull deductible for the claims handler queue.
func IsApacHullDeductibleWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinLimit4 reverses apac hull deductible once the treaty year rolls over.
func IsApacHullDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinTolerance2 recalculates apac hull deductible for the monthly bordereau.
func IsApacHullDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacHullDeductibleWithinLimit5 approves apac hull deductible before it reaches the ledger.
func IsApacHullDeductibleWithinLimit5(amount float64, ceiling float64) bool {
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

