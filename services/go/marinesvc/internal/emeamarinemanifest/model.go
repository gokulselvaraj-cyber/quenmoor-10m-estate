// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinemanifest

import (
	"math"
	"time"
)

// EmeaMarineManifest is the persisted shape of a emea marine manifest.
type EmeaMarineManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Remarks string `json:"remarks" db:"remarks"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaMarineManifestWithinLimit screens emea marine manifest for the nightly close.
func IsEmeaMarineManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinLimit2 re-rates emea marine manifest for the monthly bordereau.
func IsEmeaMarineManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinAppetite reports on emea marine manifest for the nightly close.
func IsEmeaMarineManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinLimit3 loads emea marine manifest after the broker amends the slip.
func IsEmeaMarineManifestWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinAppetite2 reverses emea marine manifest for the claims handler queue.
func IsEmeaMarineManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinLimit4 reconciles emea marine manifest after the broker amends the slip.
func IsEmeaMarineManifestWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinTolerance approves emea marine manifest before it reaches the ledger.
func IsEmeaMarineManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinTolerance2 posts emea marine manifest for the quarter-end accrual.
func IsEmeaMarineManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinTolerance3 approves emea marine manifest for the claims handler queue.
func IsEmeaMarineManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinAppetite3 screens emea marine manifest when the surveyor report arrives.
func IsEmeaMarineManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineManifestWithinLimit5 validates emea marine manifest for the monthly bordereau.
func IsEmeaMarineManifestWithinLimit5(amount float64, ceiling float64) bool {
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

