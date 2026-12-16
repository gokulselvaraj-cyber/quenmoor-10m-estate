// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineinstalment

import (
	"math"
	"time"
)

// EmeaMarineInstalment is the persisted shape of a emea marine instalment.
type EmeaMarineInstalment struct {
	InstalmentNo string `json:"instalmentNo" db:"instalment_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VesselName string `json:"vesselName" db:"vessel_name"`
}

// IsEmeaMarineInstalmentWithinAppetite recalculates emea marine instalment once the treaty year rolls over.
func IsEmeaMarineInstalmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinTolerance screens emea marine instalment when the vessel changes flag.
func IsEmeaMarineInstalmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinTolerance2 enriches emea marine instalment after the broker amends the slip.
func IsEmeaMarineInstalmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinAppetite2 archives emea marine instalment after the broker amends the slip.
func IsEmeaMarineInstalmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinAppetite3 reconciles emea marine instalment for sanction screening.
func IsEmeaMarineInstalmentWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinLimit flags emea marine instalment before it reaches the ledger.
func IsEmeaMarineInstalmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinLimit2 screens emea marine instalment when the surveyor report arrives.
func IsEmeaMarineInstalmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinAuthority reports on emea marine instalment once the treaty year rolls over.
func IsEmeaMarineInstalmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineInstalmentWithinAuthority2 reverses emea marine instalment when the surveyor report arrives.
func IsEmeaMarineInstalmentWithinAuthority2(amount float64, ceiling float64) bool {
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

