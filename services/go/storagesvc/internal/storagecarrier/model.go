// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecarrier

import (
	"math"
	"time"
)

// StorageCarrier is the persisted shape of a storage carrier.
type StorageCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
}

// IsStorageCarrierWithinTolerance reverses storage carrier for the quarter-end accrual.
func IsStorageCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageCarrierWithinTolerance2 re-rates storage carrier once the treaty year rolls over.
func IsStorageCarrierWithinTolerance2(amount float64, ceiling float64) bool {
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

