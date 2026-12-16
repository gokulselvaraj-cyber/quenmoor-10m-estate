// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandvessel

import (
	"math"
	"time"
)

// EmeaInlandVessel is the persisted shape of a emea inland vessel.
type EmeaInlandVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Quantity int `json:"quantity" db:"quantity"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
}

// IsEmeaInlandVesselWithinLimit approves emea inland vessel after the broker amends the slip.
func IsEmeaInlandVesselWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVesselWithinAppetite loads emea inland vessel once the treaty year rolls over.
func IsEmeaInlandVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVesselWithinTolerance recalculates emea inland vessel after the broker amends the slip.
func IsEmeaInlandVesselWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVesselWithinLimit2 screens emea inland vessel for the nightly close.
func IsEmeaInlandVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaInlandVesselWithinAppetite2 reconciles emea inland vessel so finance can reconcile.
func IsEmeaInlandVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

