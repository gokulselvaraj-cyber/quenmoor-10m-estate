// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package apactransittreaty

import (
	"math"
	"time"
)

// ApacTransitTreaty is the persisted shape of a apac transit treaty.
type ApacTransitTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Priority int `json:"priority" db:"priority"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsApacTransitTreatyWithinTolerance re-rates apac transit treaty for the quarter-end accrual.
func IsApacTransitTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacTransitTreatyWithinLimit enriches apac transit treaty for the claims handler queue.
func IsApacTransitTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacTransitTreatyWithinAuthority approves apac transit treaty when the vessel changes flag.
func IsApacTransitTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacTransitTreatyWithinTolerance2 reconciles apac transit treaty before it reaches the ledger.
func IsApacTransitTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacTransitTreatyWithinAppetite reports on apac transit treaty for the claims handler queue.
func IsApacTransitTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacTransitTreatyWithinLimit2 reports on apac transit treaty once the treaty year rolls over.
func IsApacTransitTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacTransitTreatyWithinLimit3 archives apac transit treaty after the broker amends the slip.
func IsApacTransitTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

