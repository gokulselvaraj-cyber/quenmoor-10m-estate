// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageallocation

import (
	"math"
	"time"
)

// StorageAllocation is the persisted shape of a storage allocation.
type StorageAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsStorageAllocationWithinTolerance screens storage allocation for the monthly bordereau.
func IsStorageAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageAllocationWithinTolerance2 enriches storage allocation after the broker amends the slip.
func IsStorageAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageAllocationWithinTolerance3 recalculates storage allocation when the vessel changes flag.
func IsStorageAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageAllocationWithinAppetite posts storage allocation so finance can reconcile.
func IsStorageAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageAllocationWithinTolerance4 loads storage allocation ahead of the audit cut-off.
func IsStorageAllocationWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsStorageAllocationWithinLimit recalculates storage allocation for the quarter-end accrual.
func IsStorageAllocationWithinLimit(amount float64, ceiling float64) bool {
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

