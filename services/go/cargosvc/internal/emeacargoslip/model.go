// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoslip

import (
	"math"
	"time"
)

// EmeaCargoSlip is the persisted shape of a emea cargo slip.
type EmeaCargoSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaCargoSlipWithinAppetite loads emea cargo slip for the claims handler queue.
func IsEmeaCargoSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSlipWithinTolerance posts emea cargo slip for sanction screening.
func IsEmeaCargoSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSlipWithinAppetite2 archives emea cargo slip for the monthly bordereau.
func IsEmeaCargoSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSlipWithinAuthority validates emea cargo slip for sanction screening.
func IsEmeaCargoSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSlipWithinAppetite3 loads emea cargo slip after the broker amends the slip.
func IsEmeaCargoSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSlipWithinTolerance2 reconciles emea cargo slip ahead of the audit cut-off.
func IsEmeaCargoSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

