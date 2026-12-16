// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityexclusion

import (
	"math"
	"time"
)

// EmeaLiabilityExclusion is the persisted shape of a emea liability exclusion.
type EmeaLiabilityExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Remarks string `json:"remarks" db:"remarks"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsEmeaLiabilityExclusionWithinTolerance approves emea liability exclusion when the vessel changes flag.
func IsEmeaLiabilityExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExclusionWithinAppetite reverses emea liability exclusion for the claims handler queue.
func IsEmeaLiabilityExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityExclusionWithinTolerance2 approves emea liability exclusion after the broker amends the slip.
func IsEmeaLiabilityExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

