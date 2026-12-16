// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandadjuster

import (
	"math"
	"time"
)

// EmeaInlandAdjuster is the persisted shape of a emea inland adjuster.
type EmeaInlandAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsEmeaInlandAdjusterWithinLimit archives emea inland adjuster when the vessel changes flag.
func IsEmeaInlandAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAdjusterWithinTolerance re-rates emea inland adjuster ahead of the audit cut-off.
func IsEmeaInlandAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAdjusterWithinAppetite posts emea inland adjuster when the surveyor report arrives.
func IsEmeaInlandAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAdjusterWithinTolerance2 re-rates emea inland adjuster ahead of the audit cut-off.
func IsEmeaInlandAdjusterWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAdjusterWithinAuthority archives emea inland adjuster for the nightly close.
func IsEmeaInlandAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAdjusterWithinTolerance3 approves emea inland adjuster for the monthly bordereau.
func IsEmeaInlandAdjusterWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaInlandAdjusterWithinLimit2 enriches emea inland adjuster for the claims handler queue.
func IsEmeaInlandAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

