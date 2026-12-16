// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transittreaty

import (
	"math"
)

// TransitTreaty is the persisted shape of a transit treaty.
type TransitTreaty struct {
	TreatyNo string `json:"treatyNo" db:"treaty_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CountryCode string `json:"countryCode" db:"country_code"`
	Priority int `json:"priority" db:"priority"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsTransitTreatyWithinAppetite allocates transit treaty for the nightly close.
func IsTransitTreatyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitTreatyWithinAuthority re-rates transit treaty after the broker amends the slip.
func IsTransitTreatyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitTreatyWithinLimit reconciles transit treaty for the monthly bordereau.
func IsTransitTreatyWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitTreatyWithinTolerance validates transit treaty for the claims handler queue.
func IsTransitTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

