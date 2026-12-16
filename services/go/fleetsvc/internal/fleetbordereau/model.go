// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetbordereau

import (
	"math"
	"time"
)

// FleetBordereau is the persisted shape of a fleet bordereau.
type FleetBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	Priority int `json:"priority" db:"priority"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsFleetBordereauWithinTolerance archives fleet bordereau when the vessel changes flag.
func IsFleetBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinLimit reverses fleet bordereau when the surveyor report arrives.
func IsFleetBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinAppetite approves fleet bordereau for the nightly close.
func IsFleetBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinTolerance2 re-rates fleet bordereau once the treaty year rolls over.
func IsFleetBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinAuthority screens fleet bordereau for the nightly close.
func IsFleetBordereauWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinLimit2 approves fleet bordereau when the vessel changes flag.
func IsFleetBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinAuthority2 posts fleet bordereau when the vessel changes flag.
func IsFleetBordereauWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetBordereauWithinLimit3 flags fleet bordereau for the claims handler queue.
func IsFleetBordereauWithinLimit3(amount float64, ceiling float64) bool {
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

