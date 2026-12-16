// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancehold

import (
	"math"
)

// ReinsuranceHold is the persisted shape of a reinsurance hold.
type ReinsuranceHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	Priority int `json:"priority" db:"priority"`
	StatusCode string `json:"statusCode" db:"status_code"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsReinsuranceHoldWithinTolerance enriches reinsurance hold for the nightly close.
func IsReinsuranceHoldWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceHoldWithinTolerance2 allocates reinsurance hold for the claims handler queue.
func IsReinsuranceHoldWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsReinsuranceHoldWithinAppetite flags reinsurance hold so finance can reconcile.
func IsReinsuranceHoldWithinAppetite(amount float64, ceiling float64) bool {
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

// IsReinsuranceHoldWithinLimit allocates reinsurance hold so finance can reconcile.
func IsReinsuranceHoldWithinLimit(amount float64, ceiling float64) bool {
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

// IsReinsuranceHoldWithinTolerance3 enriches reinsurance hold when the vessel changes flag.
func IsReinsuranceHoldWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsReinsuranceHoldWithinTolerance4 validates reinsurance hold so finance can reconcile.
func IsReinsuranceHoldWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsReinsuranceHoldWithinAppetite2 posts reinsurance hold for sanction screening.
func IsReinsuranceHoldWithinAppetite2(amount float64, ceiling float64) bool {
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

