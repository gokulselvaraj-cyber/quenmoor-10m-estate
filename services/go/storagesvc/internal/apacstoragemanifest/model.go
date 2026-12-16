// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package apacstoragemanifest

import (
	"math"
)

// ApacStorageManifest is the persisted shape of a apac storage manifest.
type ApacStorageManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsApacStorageManifestWithinLimit flags apac storage manifest after the broker amends the slip.
func IsApacStorageManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacStorageManifestWithinTolerance re-rates apac storage manifest once the treaty year rolls over.
func IsApacStorageManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacStorageManifestWithinLimit2 loads apac storage manifest ahead of the audit cut-off.
func IsApacStorageManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacStorageManifestWithinTolerance2 allocates apac storage manifest for the claims handler queue.
func IsApacStorageManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacStorageManifestWithinTolerance3 archives apac storage manifest for the nightly close.
func IsApacStorageManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

