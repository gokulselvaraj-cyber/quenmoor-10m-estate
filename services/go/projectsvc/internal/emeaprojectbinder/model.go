// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectbinder

import (
	"math"
)

// EmeaProjectBinder is the persisted shape of a emea project binder.
type EmeaProjectBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaProjectBinderWithinLimit validates emea project binder once the treaty year rolls over.
func IsEmeaProjectBinderWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinAppetite reconciles emea project binder for the monthly bordereau.
func IsEmeaProjectBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinAppetite2 reverses emea project binder once the treaty year rolls over.
func IsEmeaProjectBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinAppetite3 recalculates emea project binder so finance can reconcile.
func IsEmeaProjectBinderWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinLimit2 reports on emea project binder for the monthly bordereau.
func IsEmeaProjectBinderWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinLimit3 reverses emea project binder ahead of the audit cut-off.
func IsEmeaProjectBinderWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinTolerance approves emea project binder for the nightly close.
func IsEmeaProjectBinderWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinTolerance2 reverses emea project binder for the claims handler queue.
func IsEmeaProjectBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinLimit4 allocates emea project binder once the treaty year rolls over.
func IsEmeaProjectBinderWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinTolerance3 archives emea project binder once the treaty year rolls over.
func IsEmeaProjectBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectBinderWithinAppetite4 allocates emea project binder for the quarter-end accrual.
func IsEmeaProjectBinderWithinAppetite4(amount float64, ceiling float64) bool {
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

