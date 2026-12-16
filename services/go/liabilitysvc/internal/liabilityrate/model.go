// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityrate

import (
	"math"
	"time"
)

// LiabilityRate is the persisted shape of a liability rate.
type LiabilityRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsLiabilityRateWithinTolerance validates liability rate when the surveyor report arrives.
func IsLiabilityRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinAppetite reconciles liability rate so finance can reconcile.
func IsLiabilityRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinLimit reconciles liability rate once the treaty year rolls over.
func IsLiabilityRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinAppetite2 validates liability rate once the treaty year rolls over.
func IsLiabilityRateWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinAppetite3 re-rates liability rate before it reaches the ledger.
func IsLiabilityRateWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinTolerance2 reverses liability rate before it reaches the ledger.
func IsLiabilityRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinLimit2 allocates liability rate before it reaches the ledger.
func IsLiabilityRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinLimit3 reports on liability rate for the quarter-end accrual.
func IsLiabilityRateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinAppetite4 reconciles liability rate ahead of the audit cut-off.
func IsLiabilityRateWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinLimit4 reports on liability rate after the broker amends the slip.
func IsLiabilityRateWithinLimit4(amount float64, ceiling float64) bool {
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

// IsLiabilityRateWithinTolerance3 extracts liability rate once the treaty year rolls over.
func IsLiabilityRateWithinTolerance3(amount float64, ceiling float64) bool {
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

