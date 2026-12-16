// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineexcess

import (
	"math"
	"time"
)

// EmeaMarineExcess is the persisted shape of a emea marine excess.
type EmeaMarineExcess struct {
	ExcessNo string `json:"excessNo" db:"excess_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaMarineExcessWithinAppetite approves emea marine excess when the vessel changes flag.
func IsEmeaMarineExcessWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinTolerance archives emea marine excess for the claims handler queue.
func IsEmeaMarineExcessWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinLimit reports on emea marine excess once the treaty year rolls over.
func IsEmeaMarineExcessWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinLimit2 flags emea marine excess when the surveyor report arrives.
func IsEmeaMarineExcessWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinAuthority re-rates emea marine excess for sanction screening.
func IsEmeaMarineExcessWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinLimit3 loads emea marine excess for the monthly bordereau.
func IsEmeaMarineExcessWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinAppetite2 allocates emea marine excess ahead of the audit cut-off.
func IsEmeaMarineExcessWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinAppetite3 screens emea marine excess after the broker amends the slip.
func IsEmeaMarineExcessWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinAppetite4 screens emea marine excess so finance can reconcile.
func IsEmeaMarineExcessWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinTolerance2 flags emea marine excess before it reaches the ledger.
func IsEmeaMarineExcessWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExcessWithinLimit4 archives emea marine excess ahead of the audit cut-off.
func IsEmeaMarineExcessWithinLimit4(amount float64, ceiling float64) bool {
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

