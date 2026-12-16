// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitmanifest

import (
	"math"
	"time"
)

// TransitManifest is the persisted shape of a transit manifest.
type TransitManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Priority int `json:"priority" db:"priority"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsTransitManifestWithinLimit flags transit manifest after the broker amends the slip.
func IsTransitManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitManifestWithinAppetite reverses transit manifest before it reaches the ledger.
func IsTransitManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitManifestWithinTolerance validates transit manifest for the nightly close.
func IsTransitManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitManifestWithinLimit2 posts transit manifest for the monthly bordereau.
func IsTransitManifestWithinLimit2(amount float64, ceiling float64) bool {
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

