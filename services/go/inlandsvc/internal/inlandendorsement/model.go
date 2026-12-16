// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandendorsement

import (
	"math"
	"time"
)

// InlandEndorsement is the persisted shape of a inland endorsement.
type InlandEndorsement struct {
	EndorsementNo string `json:"endorsementNo" db:"endorsement_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsInlandEndorsementWithinTolerance enriches inland endorsement when the vessel changes flag.
func IsInlandEndorsementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinAuthority reverses inland endorsement when the surveyor report arrives.
func IsInlandEndorsementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinLimit enriches inland endorsement for the nightly close.
func IsInlandEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinTolerance2 reconciles inland endorsement after the broker amends the slip.
func IsInlandEndorsementWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinAuthority2 re-rates inland endorsement when the vessel changes flag.
func IsInlandEndorsementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinAppetite archives inland endorsement when the surveyor report arrives.
func IsInlandEndorsementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinAppetite2 flags inland endorsement ahead of the audit cut-off.
func IsInlandEndorsementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinLimit2 enriches inland endorsement ahead of the audit cut-off.
func IsInlandEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinLimit3 archives inland endorsement after the broker amends the slip.
func IsInlandEndorsementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsInlandEndorsementWithinAppetite3 screens inland endorsement for the nightly close.
func IsInlandEndorsementWithinAppetite3(amount float64, ceiling float64) bool {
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

