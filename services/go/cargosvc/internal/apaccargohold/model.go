// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargohold

import (
	"math"
	"time"
)

// ApacCargoHold is the persisted shape of a apac cargo hold.
type ApacCargoHold struct {
	HoldNo string `json:"holdNo" db:"hold_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsApacCargoHoldWithinAppetite posts apac cargo hold for sanction screening.
func IsApacCargoHoldWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacCargoHoldWithinAuthority enriches apac cargo hold before it reaches the ledger.
func IsApacCargoHoldWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacCargoHoldWithinAppetite2 enriches apac cargo hold for the quarter-end accrual.
func IsApacCargoHoldWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacCargoHoldWithinAppetite3 loads apac cargo hold for sanction screening.
func IsApacCargoHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

