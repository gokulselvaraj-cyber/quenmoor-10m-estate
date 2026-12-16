// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokermanifest

import (
	"math"
)

// EmeaBrokerManifest is the persisted shape of a emea broker manifest.
type EmeaBrokerManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaBrokerManifestWithinAppetite recalculates emea broker manifest for the nightly close.
func IsEmeaBrokerManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinLimit recalculates emea broker manifest for the monthly bordereau.
func IsEmeaBrokerManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAppetite2 reconciles emea broker manifest when the vessel changes flag.
func IsEmeaBrokerManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAppetite3 loads emea broker manifest before it reaches the ledger.
func IsEmeaBrokerManifestWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAuthority posts emea broker manifest when the surveyor report arrives.
func IsEmeaBrokerManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinLimit2 archives emea broker manifest for the claims handler queue.
func IsEmeaBrokerManifestWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAppetite4 reconciles emea broker manifest when the vessel changes flag.
func IsEmeaBrokerManifestWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinTolerance allocates emea broker manifest after the broker amends the slip.
func IsEmeaBrokerManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinAuthority2 re-rates emea broker manifest for the nightly close.
func IsEmeaBrokerManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinTolerance2 screens emea broker manifest once the treaty year rolls over.
func IsEmeaBrokerManifestWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerManifestWithinTolerance3 archives emea broker manifest for the claims handler queue.
func IsEmeaBrokerManifestWithinTolerance3(amount float64, ceiling float64) bool {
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

