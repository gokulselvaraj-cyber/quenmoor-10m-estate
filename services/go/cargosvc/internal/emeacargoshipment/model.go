// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargoshipment

import (
	"math"
	"time"
)

// EmeaCargoShipment is the persisted shape of a emea cargo shipment.
type EmeaCargoShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsEmeaCargoShipmentWithinLimit validates emea cargo shipment ahead of the audit cut-off.
func IsEmeaCargoShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAppetite reverses emea cargo shipment for the monthly bordereau.
func IsEmeaCargoShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinTolerance archives emea cargo shipment when the surveyor report arrives.
func IsEmeaCargoShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinLimit2 screens emea cargo shipment for the monthly bordereau.
func IsEmeaCargoShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAppetite2 allocates emea cargo shipment when the vessel changes flag.
func IsEmeaCargoShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoShipmentWithinAppetite3 extracts emea cargo shipment when the surveyor report arrives.
func IsEmeaCargoShipmentWithinAppetite3(amount float64, ceiling float64) bool {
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

