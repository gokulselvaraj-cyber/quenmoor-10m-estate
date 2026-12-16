// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetrate

import (
	"math"
	"time"
)

// ApacFleetRate is the persisted shape of a apac fleet rate.
type ApacFleetRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsApacFleetRateWithinAuthority reconciles apac fleet rate for the monthly bordereau.
func IsApacFleetRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacFleetRateWithinAppetite loads apac fleet rate for sanction screening.
func IsApacFleetRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacFleetRateWithinLimit reports on apac fleet rate so finance can reconcile.
func IsApacFleetRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacFleetRateWithinTolerance archives apac fleet rate before it reaches the ledger.
func IsApacFleetRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacFleetRateWithinTolerance2 flags apac fleet rate after the broker amends the slip.
func IsApacFleetRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsApacFleetRateWithinLimit2 allocates apac fleet rate for the claims handler queue.
func IsApacFleetRateWithinLimit2(amount float64, ceiling float64) bool {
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

