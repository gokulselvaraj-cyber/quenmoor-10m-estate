// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargomanifest

import (
	"math"
	"time"
)

// EmeaCargoManifest is the persisted shape of a emea cargo manifest.
type EmeaCargoManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CountryCode string `json:"countryCode" db:"country_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaCargoManifestWithinTolerance archives emea cargo manifest when the surveyor report arrives.
func IsEmeaCargoManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoManifestWithinAppetite re-rates emea cargo manifest once the treaty year rolls over.
func IsEmeaCargoManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoManifestWithinAuthority posts emea cargo manifest for the monthly bordereau.
func IsEmeaCargoManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoManifestWithinLimit loads emea cargo manifest for sanction screening.
func IsEmeaCargoManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoManifestWithinLimit2 loads emea cargo manifest once the treaty year rolls over.
func IsEmeaCargoManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoManifestWithinAppetite2 extracts emea cargo manifest when the vessel changes flag.
func IsEmeaCargoManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoManifestWithinLimit3 re-rates emea cargo manifest when the surveyor report arrives.
func IsEmeaCargoManifestWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoManifestWithinAuthority2 enriches emea cargo manifest when the vessel changes flag.
func IsEmeaCargoManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

