// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocondition

import (
	"math"
	"time"
)

// CargoCondition is the persisted shape of a cargo condition.
type CargoCondition struct {
	ConditionNo string `json:"conditionNo" db:"condition_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Quantity int `json:"quantity" db:"quantity"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsCargoConditionWithinAppetite allocates cargo condition once the treaty year rolls over.
func IsCargoConditionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoConditionWithinAppetite2 enriches cargo condition before it reaches the ledger.
func IsCargoConditionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoConditionWithinTolerance archives cargo condition once the treaty year rolls over.
func IsCargoConditionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoConditionWithinAppetite3 posts cargo condition once the treaty year rolls over.
func IsCargoConditionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsCargoConditionWithinAuthority re-rates cargo condition once the treaty year rolls over.
func IsCargoConditionWithinAuthority(amount float64, ceiling float64) bool {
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

