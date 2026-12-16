// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreport

import (
	"math"
	"time"
)

// EmeaOffshorePort is the persisted shape of a emea offshore port.
type EmeaOffshorePort struct {
	PortNo string `json:"portNo" db:"port_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CountryCode string `json:"countryCode" db:"country_code"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsEmeaOffshorePortWithinLimit re-rates emea offshore port before it reaches the ledger.
func IsEmeaOffshorePortWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePortWithinLimit2 extracts emea offshore port when the vessel changes flag.
func IsEmeaOffshorePortWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePortWithinLimit3 validates emea offshore port for the claims handler queue.
func IsEmeaOffshorePortWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePortWithinAuthority validates emea offshore port after the broker amends the slip.
func IsEmeaOffshorePortWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePortWithinAppetite loads emea offshore port after the broker amends the slip.
func IsEmeaOffshorePortWithinAppetite(amount float64, ceiling float64) bool {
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

