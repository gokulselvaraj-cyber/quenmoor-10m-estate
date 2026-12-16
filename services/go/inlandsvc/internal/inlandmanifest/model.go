// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandmanifest

import (
	"math"
	"time"
)

// InlandManifest is the persisted shape of a inland manifest.
type InlandManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsInlandManifestWithinLimit loads inland manifest before it reaches the ledger.
func IsInlandManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinTolerance posts inland manifest ahead of the audit cut-off.
func IsInlandManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinAppetite enriches inland manifest when the vessel changes flag.
func IsInlandManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinLimit2 posts inland manifest so finance can reconcile.
func IsInlandManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinTolerance2 loads inland manifest when the vessel changes flag.
func IsInlandManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinAuthority enriches inland manifest for sanction screening.
func IsInlandManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinLimit3 extracts inland manifest for sanction screening.
func IsInlandManifestWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinAppetite2 reports on inland manifest after the broker amends the slip.
func IsInlandManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinLimit4 reverses inland manifest once the treaty year rolls over.
func IsInlandManifestWithinLimit4(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinTolerance3 archives inland manifest before it reaches the ledger.
func IsInlandManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsInlandManifestWithinLimit5 validates inland manifest for sanction screening.
func IsInlandManifestWithinLimit5(amount float64, ceiling float64) bool {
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

