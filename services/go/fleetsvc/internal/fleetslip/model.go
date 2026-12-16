// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetslip

import (
	"math"
	"time"
)

// FleetSlip is the persisted shape of a fleet slip.
type FleetSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LineCount int `json:"lineCount" db:"line_count"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
}

// IsFleetSlipWithinTolerance posts fleet slip so finance can reconcile.
func IsFleetSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetSlipWithinLimit reverses fleet slip before it reaches the ledger.
func IsFleetSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetSlipWithinAppetite screens fleet slip before it reaches the ledger.
func IsFleetSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetSlipWithinAppetite2 reverses fleet slip for the quarter-end accrual.
func IsFleetSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetSlipWithinLimit2 reverses fleet slip for the monthly bordereau.
func IsFleetSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetSlipWithinAppetite3 reconciles fleet slip after the broker amends the slip.
func IsFleetSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsFleetSlipWithinTolerance2 loads fleet slip before it reaches the ledger.
func IsFleetSlipWithinTolerance2(amount float64, ceiling float64) bool {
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

