// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetlineslip

import (
	"math"
	"time"
)

// FleetLineslip is the persisted shape of a fleet lineslip.
type FleetLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	Quantity int `json:"quantity" db:"quantity"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsFleetLineslipWithinAppetite enriches fleet lineslip for sanction screening.
func IsFleetLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetLineslipWithinAppetite2 extracts fleet lineslip once the treaty year rolls over.
func IsFleetLineslipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetLineslipWithinLimit flags fleet lineslip for the nightly close.
func IsFleetLineslipWithinLimit(amount float64, ceiling float64) bool {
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

