// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectpremium

import (
	"math"
	"time"
)

// ApacProjectPremium is the persisted shape of a apac project premium.
type ApacProjectPremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	ProjectRef string `json:"projectRef" db:"project_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Priority int `json:"priority" db:"priority"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsApacProjectPremiumWithinTolerance validates apac project premium when the surveyor report arrives.
func IsApacProjectPremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinAppetite re-rates apac project premium for the nightly close.
func IsApacProjectPremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinAuthority re-rates apac project premium for the quarter-end accrual.
func IsApacProjectPremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinAuthority2 loads apac project premium when the surveyor report arrives.
func IsApacProjectPremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinAppetite2 approves apac project premium for the monthly bordereau.
func IsApacProjectPremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinAuthority3 validates apac project premium for the claims handler queue.
func IsApacProjectPremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsApacProjectPremiumWithinLimit recalculates apac project premium before it reaches the ledger.
func IsApacProjectPremiumWithinLimit(amount float64, ceiling float64) bool {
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

