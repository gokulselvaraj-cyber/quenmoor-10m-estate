// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinecancellation

import (
	"math"
)

// MarineCancellation is the persisted shape of a marine cancellation.
type MarineCancellation struct {
	CancellationNo string `json:"cancellationNo" db:"cancellation_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Priority int `json:"priority" db:"priority"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsMarineCancellationWithinTolerance posts marine cancellation before it reaches the ledger.
func IsMarineCancellationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineCancellationWithinLimit screens marine cancellation for the nightly close.
func IsMarineCancellationWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineCancellationWithinLimit2 reconciles marine cancellation once the treaty year rolls over.
func IsMarineCancellationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineCancellationWithinTolerance2 validates marine cancellation for the claims handler queue.
func IsMarineCancellationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineCancellationWithinTolerance3 loads marine cancellation for the claims handler queue.
func IsMarineCancellationWithinTolerance3(amount float64, ceiling float64) bool {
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

