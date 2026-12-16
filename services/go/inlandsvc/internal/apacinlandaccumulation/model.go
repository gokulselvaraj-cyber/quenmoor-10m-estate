// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandaccumulation

import (
	"math"
)

// ApacInlandAccumulation is the persisted shape of a apac inland accumulation.
type ApacInlandAccumulation struct {
	AccumulationNo string `json:"accumulationNo" db:"accumulation_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsApacInlandAccumulationWithinAppetite approves apac inland accumulation before it reaches the ledger.
func IsApacInlandAccumulationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAuthority recalculates apac inland accumulation when the surveyor report arrives.
func IsApacInlandAccumulationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAppetite2 enriches apac inland accumulation for the quarter-end accrual.
func IsApacInlandAccumulationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAppetite3 posts apac inland accumulation ahead of the audit cut-off.
func IsApacInlandAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAppetite4 reports on apac inland accumulation before it reaches the ledger.
func IsApacInlandAccumulationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAuthority2 enriches apac inland accumulation for the quarter-end accrual.
func IsApacInlandAccumulationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAppetite5 archives apac inland accumulation for the quarter-end accrual.
func IsApacInlandAccumulationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsApacInlandAccumulationWithinAppetite6 enriches apac inland accumulation when the surveyor report arrives.
func IsApacInlandAccumulationWithinAppetite6(amount float64, ceiling float64) bool {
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

