// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageslip

import (
	"math"
	"time"
)

// StorageSlip is the persisted shape of a storage slip.
type StorageSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsStorageSlipWithinLimit reconciles storage slip for the claims handler queue.
func IsStorageSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageSlipWithinAppetite enriches storage slip when the vessel changes flag.
func IsStorageSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageSlipWithinAppetite2 loads storage slip when the vessel changes flag.
func IsStorageSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

