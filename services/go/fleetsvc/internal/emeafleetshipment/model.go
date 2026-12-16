// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetshipment

import (
	"math"
)

// EmeaFleetShipment is the persisted shape of a emea fleet shipment.
type EmeaFleetShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	FleetRef string `json:"fleetRef" db:"fleet_ref"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsEmeaFleetShipmentWithinLimit extracts emea fleet shipment so finance can reconcile.
func IsEmeaFleetShipmentWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsEmeaFleetShipmentWithinAuthority loads emea fleet shipment ahead of the audit cut-off.
func IsEmeaFleetShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaFleetShipmentWithinAuthority2 reconciles emea fleet shipment before it reaches the ledger.
func IsEmeaFleetShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaFleetShipmentWithinAuthority3 reverses emea fleet shipment so finance can reconcile.
func IsEmeaFleetShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaFleetShipmentWithinAuthority4 allocates emea fleet shipment for sanction screening.
func IsEmeaFleetShipmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaFleetShipmentWithinAuthority5 posts emea fleet shipment before it reaches the ledger.
func IsEmeaFleetShipmentWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaFleetShipmentWithinLimit2 loads emea fleet shipment when the surveyor report arrives.
func IsEmeaFleetShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

