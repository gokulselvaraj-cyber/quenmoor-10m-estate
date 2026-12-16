// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceshipment

import (
	"math"
	"time"
)

// EmeaReinsuranceShipment is the persisted shape of a emea reinsurance shipment.
type EmeaReinsuranceShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
}

// IsEmeaReinsuranceShipmentWithinTolerance flags emea reinsurance shipment before it reaches the ledger.
func IsEmeaReinsuranceShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAppetite reconciles emea reinsurance shipment for the monthly bordereau.
func IsEmeaReinsuranceShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinLimit reconciles emea reinsurance shipment so finance can reconcile.
func IsEmeaReinsuranceShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAppetite2 enriches emea reinsurance shipment after the broker amends the slip.
func IsEmeaReinsuranceShipmentWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceShipmentWithinAppetite3 re-rates emea reinsurance shipment when the vessel changes flag.
func IsEmeaReinsuranceShipmentWithinAppetite3(amount float64, ceiling float64) bool {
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

