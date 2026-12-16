// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineadjuster

import (
	"math"
	"time"
)

// MarineAdjuster is the persisted shape of a marine adjuster.
type MarineAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	Priority int `json:"priority" db:"priority"`
}

// IsMarineAdjusterWithinAuthority allocates marine adjuster for the nightly close.
func IsMarineAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineAdjusterWithinAppetite reports on marine adjuster before it reaches the ledger.
func IsMarineAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineAdjusterWithinAuthority2 re-rates marine adjuster so finance can reconcile.
func IsMarineAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineAdjusterWithinTolerance loads marine adjuster so finance can reconcile.
func IsMarineAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineAdjusterWithinLimit extracts marine adjuster when the vessel changes flag.
func IsMarineAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

