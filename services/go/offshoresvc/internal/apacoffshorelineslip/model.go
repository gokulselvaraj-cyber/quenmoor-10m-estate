// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorelineslip

import (
	"math"
	"time"
)

// ApacOffshoreLineslip is the persisted shape of a apac offshore lineslip.
type ApacOffshoreLineslip struct {
	LineslipNo string `json:"lineslipNo" db:"lineslip_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Priority int `json:"priority" db:"priority"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsApacOffshoreLineslipWithinLimit enriches apac offshore lineslip for the claims handler queue.
func IsApacOffshoreLineslipWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacOffshoreLineslipWithinAppetite reconciles apac offshore lineslip for the nightly close.
func IsApacOffshoreLineslipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacOffshoreLineslipWithinLimit2 flags apac offshore lineslip after the broker amends the slip.
func IsApacOffshoreLineslipWithinLimit2(amount float64, ceiling float64) bool {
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

