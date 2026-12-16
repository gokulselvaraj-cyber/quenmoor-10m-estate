// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargovessel

import (
	"math"
	"time"
)

// EmeaCargoVessel is the persisted shape of a emea cargo vessel.
type EmeaCargoVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Priority int `json:"priority" db:"priority"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsEmeaCargoVesselWithinAuthority loads emea cargo vessel for sanction screening.
func IsEmeaCargoVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinAppetite reports on emea cargo vessel after the broker amends the slip.
func IsEmeaCargoVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinLimit validates emea cargo vessel when the surveyor report arrives.
func IsEmeaCargoVesselWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinAuthority2 validates emea cargo vessel after the broker amends the slip.
func IsEmeaCargoVesselWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinAppetite2 flags emea cargo vessel once the treaty year rolls over.
func IsEmeaCargoVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinLimit2 reverses emea cargo vessel after the broker amends the slip.
func IsEmeaCargoVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinAuthority3 reconciles emea cargo vessel for the nightly close.
func IsEmeaCargoVesselWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinAppetite3 reconciles emea cargo vessel after the broker amends the slip.
func IsEmeaCargoVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinAppetite4 validates emea cargo vessel for the nightly close.
func IsEmeaCargoVesselWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoVesselWithinTolerance recalculates emea cargo vessel once the treaty year rolls over.
func IsEmeaCargoVesselWithinTolerance(amount float64, ceiling float64) bool {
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

