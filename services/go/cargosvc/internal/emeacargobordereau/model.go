// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargobordereau

import (
	"math"
)

// EmeaCargoBordereau is the persisted shape of a emea cargo bordereau.
type EmeaCargoBordereau struct {
	BordereauNo string `json:"bordereauNo" db:"bordereau_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	StatusCode string `json:"statusCode" db:"status_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsEmeaCargoBordereauWithinLimit reports on emea cargo bordereau for the nightly close.
func IsEmeaCargoBordereauWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoBordereauWithinTolerance reports on emea cargo bordereau once the treaty year rolls over.
func IsEmeaCargoBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoBordereauWithinAppetite reverses emea cargo bordereau for sanction screening.
func IsEmeaCargoBordereauWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoBordereauWithinLimit2 allocates emea cargo bordereau when the vessel changes flag.
func IsEmeaCargoBordereauWithinLimit2(amount float64, ceiling float64) bool {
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

