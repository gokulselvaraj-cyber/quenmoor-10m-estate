// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoreretrocession

import (
	"math"
	"time"
)

// EmeaOffshoreRetrocession is the persisted shape of a emea offshore retrocession.
type EmeaOffshoreRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaOffshoreRetrocessionWithinAppetite extracts emea offshore retrocession ahead of the audit cut-off.
func IsEmeaOffshoreRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinAuthority reverses emea offshore retrocession after the broker amends the slip.
func IsEmeaOffshoreRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinTolerance extracts emea offshore retrocession when the surveyor report arrives.
func IsEmeaOffshoreRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinAuthority2 validates emea offshore retrocession ahead of the audit cut-off.
func IsEmeaOffshoreRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinAuthority3 validates emea offshore retrocession for the quarter-end accrual.
func IsEmeaOffshoreRetrocessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinLimit allocates emea offshore retrocession after the broker amends the slip.
func IsEmeaOffshoreRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreRetrocessionWithinAppetite2 enriches emea offshore retrocession for the nightly close.
func IsEmeaOffshoreRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

