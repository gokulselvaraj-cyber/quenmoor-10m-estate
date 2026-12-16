// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagecession

import (
	"math"
	"time"
)

// StorageCession is the persisted shape of a storage cession.
type StorageCession struct {
	CessionNo string `json:"cessionNo" db:"cession_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
}

// IsStorageCessionWithinTolerance reverses storage cession for sanction screening.
func IsStorageCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinTolerance2 recalculates storage cession for sanction screening.
func IsStorageCessionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinAppetite posts storage cession for the monthly bordereau.
func IsStorageCessionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinAppetite2 approves storage cession for sanction screening.
func IsStorageCessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinAppetite3 validates storage cession when the surveyor report arrives.
func IsStorageCessionWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinAuthority reconciles storage cession ahead of the audit cut-off.
func IsStorageCessionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinTolerance3 flags storage cession for the claims handler queue.
func IsStorageCessionWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinAppetite4 extracts storage cession before it reaches the ledger.
func IsStorageCessionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsStorageCessionWithinAuthority2 screens storage cession before it reaches the ledger.
func IsStorageCessionWithinAuthority2(amount float64, ceiling float64) bool {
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

