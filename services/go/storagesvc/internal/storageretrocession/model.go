// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageretrocession

import (
	"math"
	"time"
)

// StorageRetrocession is the persisted shape of a storage retrocession.
type StorageRetrocession struct {
	RetrocessionNo string `json:"retrocessionNo" db:"retrocession_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsStorageRetrocessionWithinAuthority re-rates storage retrocession for sanction screening.
func IsStorageRetrocessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinAuthority2 validates storage retrocession after the broker amends the slip.
func IsStorageRetrocessionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinTolerance flags storage retrocession for the quarter-end accrual.
func IsStorageRetrocessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinLimit archives storage retrocession for the quarter-end accrual.
func IsStorageRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinAppetite validates storage retrocession after the broker amends the slip.
func IsStorageRetrocessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinAppetite2 extracts storage retrocession for the monthly bordereau.
func IsStorageRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinAppetite3 flags storage retrocession after the broker amends the slip.
func IsStorageRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinLimit2 extracts storage retrocession before it reaches the ledger.
func IsStorageRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinTolerance2 extracts storage retrocession for the claims handler queue.
func IsStorageRetrocessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinLimit3 archives storage retrocession so finance can reconcile.
func IsStorageRetrocessionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsStorageRetrocessionWithinTolerance3 extracts storage retrocession for the quarter-end accrual.
func IsStorageRetrocessionWithinTolerance3(amount float64, ceiling float64) bool {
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

