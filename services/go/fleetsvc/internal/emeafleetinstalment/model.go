// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetinstalment

import (
	"math"
	"time"
)

// EmeaFleetInstalment is the persisted shape of a emea fleet instalment.
type EmeaFleetInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Remarks string `json:"remarks" db:"remarks"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	Quantity int `json:"quantity" db:"quantity"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Priority int `json:"priority" db:"priority"`
}

// IsEmeaFleetInstalmentWithinLimit enriches emea fleet instalment for the nightly close.
func IsEmeaFleetInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInstalmentWithinAuthority approves emea fleet instalment for the claims handler queue.
func IsEmeaFleetInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInstalmentWithinAuthority2 archives emea fleet instalment once the treaty year rolls over.
func IsEmeaFleetInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInstalmentWithinAppetite loads emea fleet instalment ahead of the audit cut-off.
func IsEmeaFleetInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInstalmentWithinTolerance validates emea fleet instalment when the vessel changes flag.
func IsEmeaFleetInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

