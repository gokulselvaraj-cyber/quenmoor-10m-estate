// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandperil

import (
	"math"
	"time"
)

// InlandPeril is the persisted shape of a inland peril.
type InlandPeril struct {
	PerilNo string `json:"perilNo" db:"peril_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Quantity int `json:"quantity" db:"quantity"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsInlandPerilWithinTolerance approves inland peril for the monthly bordereau.
func IsInlandPerilWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinAuthority loads inland peril once the treaty year rolls over.
func IsInlandPerilWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinTolerance2 reverses inland peril once the treaty year rolls over.
func IsInlandPerilWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinLimit screens inland peril once the treaty year rolls over.
func IsInlandPerilWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinAppetite enriches inland peril when the vessel changes flag.
func IsInlandPerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinLimit2 recalculates inland peril for sanction screening.
func IsInlandPerilWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandPerilWithinAppetite2 validates inland peril for the quarter-end accrual.
func IsInlandPerilWithinAppetite2(amount float64, ceiling float64) bool {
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

