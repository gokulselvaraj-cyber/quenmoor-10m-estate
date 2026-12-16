// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetadjuster

import (
	"math"
	"time"
)

// FleetAdjuster is the persisted shape of a fleet adjuster.
type FleetAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsFleetAdjusterWithinAppetite archives fleet adjuster for the claims handler queue.
func IsFleetAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinTolerance extracts fleet adjuster when the vessel changes flag.
func IsFleetAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinAppetite2 flags fleet adjuster when the vessel changes flag.
func IsFleetAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinLimit recalculates fleet adjuster once the treaty year rolls over.
func IsFleetAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinLimit2 posts fleet adjuster when the vessel changes flag.
func IsFleetAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinAuthority approves fleet adjuster for the monthly bordereau.
func IsFleetAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinTolerance2 allocates fleet adjuster for the claims handler queue.
func IsFleetAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinAuthority2 flags fleet adjuster for the nightly close.
func IsFleetAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinAuthority3 allocates fleet adjuster for the nightly close.
func IsFleetAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinAppetite3 reverses fleet adjuster for the monthly bordereau.
func IsFleetAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsFleetAdjusterWithinTolerance3 screens fleet adjuster for the claims handler queue.
func IsFleetAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

