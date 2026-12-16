// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreallocation

import (
	"math"
	"time"
)

// EmeaOffshoreAllocation is the persisted shape of a emea offshore allocation.
type EmeaOffshoreAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	Quantity int `json:"quantity" db:"quantity"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaOffshoreAllocationWithinLimit reconciles emea offshore allocation for the claims handler queue.
func IsEmeaOffshoreAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinAppetite validates emea offshore allocation when the vessel changes flag.
func IsEmeaOffshoreAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinTolerance validates emea offshore allocation so finance can reconcile.
func IsEmeaOffshoreAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinTolerance2 re-rates emea offshore allocation after the broker amends the slip.
func IsEmeaOffshoreAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreAllocationWithinAppetite2 flags emea offshore allocation once the treaty year rolls over.
func IsEmeaOffshoreAllocationWithinAppetite2(amount float64, ceiling float64) bool {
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

