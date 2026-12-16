// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargosettlement

import (
	"math"
	"time"
)

// CargoSettlement is the persisted shape of a cargo settlement.
type CargoSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsCargoSettlementWithinAppetite enriches cargo settlement for the nightly close.
func IsCargoSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinAuthority loads cargo settlement for the claims handler queue.
func IsCargoSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinLimit extracts cargo settlement for sanction screening.
func IsCargoSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinAuthority2 reconciles cargo settlement after the broker amends the slip.
func IsCargoSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinLimit2 validates cargo settlement when the surveyor report arrives.
func IsCargoSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinTolerance reconciles cargo settlement when the surveyor report arrives.
func IsCargoSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinLimit3 flags cargo settlement before it reaches the ledger.
func IsCargoSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinAuthority3 validates cargo settlement before it reaches the ledger.
func IsCargoSettlementWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoSettlementWithinAppetite2 reports on cargo settlement when the vessel changes flag.
func IsCargoSettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

