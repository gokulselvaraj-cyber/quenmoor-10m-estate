// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandshipment

import (
	"math"
	"time"
)

// EmeaInlandShipment is the persisted shape of a emea inland shipment.
type EmeaInlandShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	InlandRef string `json:"inlandRef" db:"inland_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
}

// IsEmeaInlandShipmentWithinTolerance flags emea inland shipment for the claims handler queue.
func IsEmeaInlandShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaInlandShipmentWithinAppetite validates emea inland shipment when the surveyor report arrives.
func IsEmeaInlandShipmentWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaInlandShipmentWithinLimit validates emea inland shipment for the claims handler queue.
func IsEmeaInlandShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaInlandShipmentWithinAuthority reverses emea inland shipment for the claims handler queue.
func IsEmeaInlandShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaInlandShipmentWithinTolerance2 loads emea inland shipment when the vessel changes flag.
func IsEmeaInlandShipmentWithinTolerance2(amount float64, ceiling float64) bool {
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

