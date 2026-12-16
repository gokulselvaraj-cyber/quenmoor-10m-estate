// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitlineslip

import (
	"math"
	"time"
)

// TransitLineslip is the persisted shape of a transit lineslip.
type TransitLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Priority int `json:"priority" db:"priority"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsTransitLineslipWithinLimit allocates transit lineslip for the claims handler queue.
func IsTransitLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinTolerance enriches transit lineslip once the treaty year rolls over.
func IsTransitLineslipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinAuthority extracts transit lineslip for the quarter-end accrual.
func IsTransitLineslipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinAuthority2 posts transit lineslip so finance can reconcile.
func IsTransitLineslipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitLineslipWithinTolerance2 enriches transit lineslip once the treaty year rolls over.
func IsTransitLineslipWithinTolerance2(amount float64, ceiling float64) bool {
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

