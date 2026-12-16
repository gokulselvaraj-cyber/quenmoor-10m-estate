// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinemanifest

import (
	"math"
	"time"
)

// MarineManifest is the persisted shape of a marine manifest.
type MarineManifest struct {
	ManifestNo string `json:"manifestNo" db:"manifest_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Remarks string `json:"remarks" db:"remarks"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsMarineManifestWithinTolerance archives marine manifest before it reaches the ledger.
func IsMarineManifestWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineManifestWithinLimit enriches marine manifest for the quarter-end accrual.
func IsMarineManifestWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineManifestWithinAuthority screens marine manifest ahead of the audit cut-off.
func IsMarineManifestWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineManifestWithinAuthority2 validates marine manifest when the surveyor report arrives.
func IsMarineManifestWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineManifestWithinAppetite approves marine manifest after the broker amends the slip.
func IsMarineManifestWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineManifestWithinAppetite2 validates marine manifest for the quarter-end accrual.
func IsMarineManifestWithinAppetite2(amount float64, ceiling float64) bool {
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

