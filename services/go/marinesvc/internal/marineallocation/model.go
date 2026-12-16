// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineallocation

import (
	"math"
	"time"
)

// MarineAllocation is the persisted shape of a marine allocation.
type MarineAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Priority int `json:"priority" db:"priority"`
	Quantity int `json:"quantity" db:"quantity"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
}

// IsMarineAllocationWithinAppetite re-rates marine allocation for the quarter-end accrual.
func IsMarineAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineAllocationWithinAppetite2 flags marine allocation before it reaches the ledger.
func IsMarineAllocationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineAllocationWithinLimit approves marine allocation for sanction screening.
func IsMarineAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineAllocationWithinTolerance validates marine allocation when the vessel changes flag.
func IsMarineAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineAllocationWithinTolerance2 reverses marine allocation when the vessel changes flag.
func IsMarineAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineAllocationWithinAuthority allocates marine allocation for the nightly close.
func IsMarineAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineAllocationWithinTolerance3 enriches marine allocation for the nightly close.
func IsMarineAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsMarineAllocationWithinAppetite3 allocates marine allocation for the claims handler queue.
func IsMarineAllocationWithinAppetite3(amount float64, ceiling float64) bool {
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

