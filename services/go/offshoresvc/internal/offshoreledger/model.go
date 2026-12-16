// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreledger

import (
	"math"
	"time"
)

// OffshoreLedger is the persisted shape of a offshore ledger.
type OffshoreLedger struct {
	LedgerNo string `json:"ledgerNo" db:"ledger_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
}

// IsOffshoreLedgerWithinAppetite reconciles offshore ledger when the vessel changes flag.
func IsOffshoreLedgerWithinAppetite(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinAuthority approves offshore ledger for the nightly close.
func IsOffshoreLedgerWithinAuthority(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinTolerance archives offshore ledger for the monthly bordereau.
func IsOffshoreLedgerWithinTolerance(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinTolerance2 screens offshore ledger once the treaty year rolls over.
func IsOffshoreLedgerWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinLimit loads offshore ledger for sanction screening.
func IsOffshoreLedgerWithinLimit(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinAuthority2 flags offshore ledger when the vessel changes flag.
func IsOffshoreLedgerWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinLimit2 reverses offshore ledger for the quarter-end accrual.
func IsOffshoreLedgerWithinLimit2(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinTolerance3 loads offshore ledger after the broker amends the slip.
func IsOffshoreLedgerWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsOffshoreLedgerWithinLimit3 loads offshore ledger after the broker amends the slip.
func IsOffshoreLedgerWithinLimit3(amount float64, ceiling float64) bool {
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

