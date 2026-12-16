// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityvessel

import (
	"math"
)

// LiabilityVessel is the persisted shape of a liability vessel.
type LiabilityVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
}

// IsLiabilityVesselWithinAppetite extracts liability vessel once the treaty year rolls over.
func IsLiabilityVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityVesselWithinAuthority flags liability vessel for sanction screening.
func IsLiabilityVesselWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityVesselWithinAppetite2 reports on liability vessel so finance can reconcile.
func IsLiabilityVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

