// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package apacbrokervessel

import (
	"math"
	"time"
)

// ApacBrokerVessel is the persisted shape of a apac broker vessel.
type ApacBrokerVessel struct {
	VesselNo string `json:"vesselNo" db:"vessel_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Priority int `json:"priority" db:"priority"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Remarks string `json:"remarks" db:"remarks"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsApacBrokerVesselWithinLimit recalculates apac broker vessel when the surveyor report arrives.
func IsApacBrokerVesselWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacBrokerVesselWithinAppetite posts apac broker vessel after the broker amends the slip.
func IsApacBrokerVesselWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacBrokerVesselWithinTolerance reverses apac broker vessel for the claims handler queue.
func IsApacBrokerVesselWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacBrokerVesselWithinLimit2 approves apac broker vessel before it reaches the ledger.
func IsApacBrokerVesselWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacBrokerVesselWithinAppetite2 re-rates apac broker vessel for sanction screening.
func IsApacBrokerVesselWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacBrokerVesselWithinAppetite3 screens apac broker vessel before it reaches the ledger.
func IsApacBrokerVesselWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacBrokerVesselWithinTolerance2 extracts apac broker vessel for the monthly bordereau.
func IsApacBrokerVesselWithinTolerance2(amount float64, ceiling float64) bool {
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

