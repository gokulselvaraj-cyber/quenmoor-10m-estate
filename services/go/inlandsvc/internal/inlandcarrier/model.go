// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcarrier

import (
	"math"
	"time"
)

// InlandCarrier is the persisted shape of a inland carrier.
type InlandCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	Priority int `json:"priority" db:"priority"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	StatusCode string `json:"statusCode" db:"status_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsInlandCarrierWithinLimit reverses inland carrier before it reaches the ledger.
func IsInlandCarrierWithinLimit(amount float64, ceiling float64) bool {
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

// IsInlandCarrierWithinAppetite reconciles inland carrier when the surveyor report arrives.
func IsInlandCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

