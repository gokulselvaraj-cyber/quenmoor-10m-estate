// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package brokerallocation

import (
	"math"
	"time"
)

// BrokerAllocation is the persisted shape of a broker allocation.
type BrokerAllocation struct {
	AllocationNo string `json:"allocationNo" db:"allocation_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsBrokerAllocationWithinAppetite re-rates broker allocation for the claims handler queue.
func IsBrokerAllocationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinLimit allocates broker allocation so finance can reconcile.
func IsBrokerAllocationWithinLimit(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinTolerance approves broker allocation for sanction screening.
func IsBrokerAllocationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinAuthority archives broker allocation when the surveyor report arrives.
func IsBrokerAllocationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinTolerance2 validates broker allocation for sanction screening.
func IsBrokerAllocationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinLimit2 loads broker allocation for the claims handler queue.
func IsBrokerAllocationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinAppetite2 posts broker allocation for the monthly bordereau.
func IsBrokerAllocationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinTolerance3 recalculates broker allocation when the vessel changes flag.
func IsBrokerAllocationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsBrokerAllocationWithinLimit3 allocates broker allocation for the nightly close.
func IsBrokerAllocationWithinLimit3(amount float64, ceiling float64) bool {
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

