// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoperil

import (
	"math"
	"time"
)

// CargoPeril is the persisted shape of a cargo peril.
type CargoPeril struct {
	PerilNo string `json:"perilNo" db:"peril_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	LineCount int `json:"lineCount" db:"line_count"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsCargoPerilWithinLimit flags cargo peril for the nightly close.
func IsCargoPerilWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoPerilWithinTolerance reverses cargo peril for the monthly bordereau.
func IsCargoPerilWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoPerilWithinTolerance2 recalculates cargo peril when the surveyor report arrives.
func IsCargoPerilWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoPerilWithinAppetite re-rates cargo peril for the quarter-end accrual.
func IsCargoPerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoPerilWithinAuthority loads cargo peril ahead of the audit cut-off.
func IsCargoPerilWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoPerilWithinAuthority2 archives cargo peril before it reaches the ledger.
func IsCargoPerilWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoPerilWithinAuthority3 recalculates cargo peril when the vessel changes flag.
func IsCargoPerilWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoPerilWithinLimit2 screens cargo peril once the treaty year rolls over.
func IsCargoPerilWithinLimit2(amount float64, ceiling float64) bool {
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

