// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityshipment

import (
	"math"
	"time"
)

// EmeaLiabilityShipment is the persisted shape of a emea liability shipment.
type EmeaLiabilityShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaLiabilityShipmentWithinAppetite enriches emea liability shipment when the surveyor report arrives.
func IsEmeaLiabilityShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityShipmentWithinAuthority reports on emea liability shipment ahead of the audit cut-off.
func IsEmeaLiabilityShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityShipmentWithinLimit approves emea liability shipment after the broker amends the slip.
func IsEmeaLiabilityShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityShipmentWithinAuthority2 extracts emea liability shipment for sanction screening.
func IsEmeaLiabilityShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityShipmentWithinTolerance archives emea liability shipment before it reaches the ledger.
func IsEmeaLiabilityShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityShipmentWithinTolerance2 archives emea liability shipment ahead of the audit cut-off.
func IsEmeaLiabilityShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityShipmentWithinAuthority3 validates emea liability shipment for the claims handler queue.
func IsEmeaLiabilityShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

