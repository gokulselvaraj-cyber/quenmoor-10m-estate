// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleettreaty

import (
	"math"
	"time"
)

// EmeaFleetTreaty is the persisted shape of a emea fleet treaty.
type EmeaFleetTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Remarks string `json:"remarks" db:"remarks"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaFleetTreatyWithinAuthority recalculates emea fleet treaty once the treaty year rolls over.
func IsEmeaFleetTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinLimit re-rates emea fleet treaty before it reaches the ledger.
func IsEmeaFleetTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinLimit2 extracts emea fleet treaty for sanction screening.
func IsEmeaFleetTreatyWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinAuthority2 re-rates emea fleet treaty for the nightly close.
func IsEmeaFleetTreatyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinAppetite allocates emea fleet treaty for the claims handler queue.
func IsEmeaFleetTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinAppetite2 re-rates emea fleet treaty when the surveyor report arrives.
func IsEmeaFleetTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinAuthority3 enriches emea fleet treaty when the surveyor report arrives.
func IsEmeaFleetTreatyWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinLimit3 reconciles emea fleet treaty once the treaty year rolls over.
func IsEmeaFleetTreatyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinLimit4 allocates emea fleet treaty once the treaty year rolls over.
func IsEmeaFleetTreatyWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetTreatyWithinTolerance validates emea fleet treaty for the nightly close.
func IsEmeaFleetTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

