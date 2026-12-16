// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandslip

import (
	"math"
	"time"
)

// EmeaInlandSlip is the persisted shape of a emea inland slip.
type EmeaInlandSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaInlandSlipWithinLimit flags emea inland slip for sanction screening.
func IsEmeaInlandSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinAppetite reconciles emea inland slip before it reaches the ledger.
func IsEmeaInlandSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinLimit2 enriches emea inland slip when the vessel changes flag.
func IsEmeaInlandSlipWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinAuthority extracts emea inland slip so finance can reconcile.
func IsEmeaInlandSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinAppetite2 screens emea inland slip for the monthly bordereau.
func IsEmeaInlandSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinTolerance reconciles emea inland slip so finance can reconcile.
func IsEmeaInlandSlipWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinAppetite3 recalculates emea inland slip for the quarter-end accrual.
func IsEmeaInlandSlipWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinAuthority2 posts emea inland slip when the surveyor report arrives.
func IsEmeaInlandSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinLimit3 approves emea inland slip before it reaches the ledger.
func IsEmeaInlandSlipWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandSlipWithinAppetite4 reports on emea inland slip when the vessel changes flag.
func IsEmeaInlandSlipWithinAppetite4(amount float64, ceiling float64) bool {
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

