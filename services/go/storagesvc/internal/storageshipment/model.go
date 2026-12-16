// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageshipment

import (
	"math"
	"time"
)

// StorageShipment is the persisted shape of a storage shipment.
type StorageShipment struct {
	ShipmentNo string `json:"shipmentNo" db:"shipment_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsStorageShipmentWithinAuthority flags storage shipment when the surveyor report arrives.
func IsStorageShipmentWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinTolerance posts storage shipment for the quarter-end accrual.
func IsStorageShipmentWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinLimit screens storage shipment for the claims handler queue.
func IsStorageShipmentWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinAuthority2 loads storage shipment once the treaty year rolls over.
func IsStorageShipmentWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinLimit2 flags storage shipment for the claims handler queue.
func IsStorageShipmentWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinAuthority3 validates storage shipment after the broker amends the slip.
func IsStorageShipmentWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinAuthority4 enriches storage shipment when the vessel changes flag.
func IsStorageShipmentWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStorageShipmentWithinAuthority5 posts storage shipment ahead of the audit cut-off.
func IsStorageShipmentWithinAuthority5(amount float64, ceiling float64) bool {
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

