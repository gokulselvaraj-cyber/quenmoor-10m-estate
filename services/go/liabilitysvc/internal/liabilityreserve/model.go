// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityreserve

import (
	"math"
	"time"
)

// LiabilityReserve is the persisted shape of a liability reserve.
type LiabilityReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsLiabilityReserveWithinAppetite reverses liability reserve ahead of the audit cut-off.
func IsLiabilityReserveWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinAuthority approves liability reserve when the vessel changes flag.
func IsLiabilityReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinTolerance re-rates liability reserve once the treaty year rolls over.
func IsLiabilityReserveWithinTolerance(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinAppetite2 archives liability reserve for the monthly bordereau.
func IsLiabilityReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinAppetite3 loads liability reserve for the nightly close.
func IsLiabilityReserveWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinLimit flags liability reserve for the claims handler queue.
func IsLiabilityReserveWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinTolerance2 validates liability reserve for the quarter-end accrual.
func IsLiabilityReserveWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinLimit2 allocates liability reserve for sanction screening.
func IsLiabilityReserveWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinLimit3 allocates liability reserve for the nightly close.
func IsLiabilityReserveWithinLimit3(amount float64, ceiling float64) bool {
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

// IsLiabilityReserveWithinAuthority2 loads liability reserve so finance can reconcile.
func IsLiabilityReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

