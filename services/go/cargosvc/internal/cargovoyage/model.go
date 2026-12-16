// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargovoyage

import (
	"math"
	"time"
)

// CargoVoyage is the persisted shape of a cargo voyage.
type CargoVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	LineCount int `json:"lineCount" db:"line_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Remarks string `json:"remarks" db:"remarks"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsCargoVoyageWithinTolerance allocates cargo voyage after the broker amends the slip.
func IsCargoVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoVoyageWithinAuthority enriches cargo voyage for the nightly close.
func IsCargoVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoVoyageWithinAppetite screens cargo voyage for the nightly close.
func IsCargoVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoVoyageWithinAppetite2 allocates cargo voyage before it reaches the ledger.
func IsCargoVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoVoyageWithinLimit flags cargo voyage when the surveyor report arrives.
func IsCargoVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoVoyageWithinAppetite3 reports on cargo voyage for sanction screening.
func IsCargoVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

