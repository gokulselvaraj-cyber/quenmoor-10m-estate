// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinereserve

import (
	"math"
)

// MarineReserve is the persisted shape of a marine reserve.
type MarineReserve struct {
	ReserveNo string `json:"reserveNo" db:"reserve_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsMarineReserveWithinAuthority posts marine reserve once the treaty year rolls over.
func IsMarineReserveWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineReserveWithinAuthority2 loads marine reserve for the monthly bordereau.
func IsMarineReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsMarineReserveWithinTolerance archives marine reserve for the claims handler queue.
func IsMarineReserveWithinTolerance(amount float64, ceiling float64) bool {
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

