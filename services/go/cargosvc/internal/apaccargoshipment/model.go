// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargoshipment

import (
	"math"
	"time"
)

// ApacCargoShipment is the persisted shape of a apac cargo shipment.
type ApacCargoShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContainerCount int `json:"containerCount" db:"container_count"`
}

// IsApacCargoShipmentWithinTolerance validates apac cargo shipment for the claims handler queue.
func IsApacCargoShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAppetite allocates apac cargo shipment for the claims handler queue.
func IsApacCargoShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacCargoShipmentWithinAppetite2 approves apac cargo shipment when the surveyor report arrives.
func IsApacCargoShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

