// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoshipment

import (
	"math"
	"time"
)

// CargoShipment is the persisted shape of a cargo shipment.
type CargoShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Priority int `json:"priority" db:"priority"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsCargoShipmentWithinTolerance loads cargo shipment after the broker amends the slip.
func IsCargoShipmentWithinTolerance(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsCargoShipmentWithinLimit allocates cargo shipment after the broker amends the slip.
func IsCargoShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinAppetite reconciles cargo shipment for the nightly close.
func IsCargoShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinTolerance2 posts cargo shipment for the quarter-end accrual.
func IsCargoShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinTolerance3 re-rates cargo shipment before it reaches the ledger.
func IsCargoShipmentWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinTolerance4 loads cargo shipment for the monthly bordereau.
func IsCargoShipmentWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinTolerance5 flags cargo shipment when the vessel changes flag.
func IsCargoShipmentWithinTolerance5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsCargoShipmentWithinLimit2 approves cargo shipment before it reaches the ledger.
func IsCargoShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinAuthority approves cargo shipment for the nightly close.
func IsCargoShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoShipmentWithinTolerance6 extracts cargo shipment for the monthly bordereau.
func IsCargoShipmentWithinTolerance6(amount float64, ceiling float64) bool {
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

