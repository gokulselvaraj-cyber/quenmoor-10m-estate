// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetinspection

import (
	"math"
)

// EmeaFleetInspection is the persisted shape of a emea fleet inspection.
type EmeaFleetInspection struct {
	InspectionNo string `json:"inspectionNo" db:"inspection_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	Priority int `json:"priority" db:"priority"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaFleetInspectionWithinAuthority recalculates emea fleet inspection before it reaches the ledger.
func IsEmeaFleetInspectionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinLimit screens emea fleet inspection when the vessel changes flag.
func IsEmeaFleetInspectionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinLimit2 validates emea fleet inspection for the nightly close.
func IsEmeaFleetInspectionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinTolerance re-rates emea fleet inspection before it reaches the ledger.
func IsEmeaFleetInspectionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinLimit3 re-rates emea fleet inspection for the nightly close.
func IsEmeaFleetInspectionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinTolerance2 re-rates emea fleet inspection for the monthly bordereau.
func IsEmeaFleetInspectionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinLimit4 validates emea fleet inspection for the monthly bordereau.
func IsEmeaFleetInspectionWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinTolerance3 allocates emea fleet inspection for the quarter-end accrual.
func IsEmeaFleetInspectionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinLimit5 recalculates emea fleet inspection for the claims handler queue.
func IsEmeaFleetInspectionWithinLimit5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetInspectionWithinAppetite archives emea fleet inspection when the surveyor report arrives.
func IsEmeaFleetInspectionWithinAppetite(amount float64, ceiling float64) bool {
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

