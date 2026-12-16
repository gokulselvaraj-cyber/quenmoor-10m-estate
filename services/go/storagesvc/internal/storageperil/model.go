// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storageperil

import (
	"math"
	"time"
)

// StoragePeril is the persisted shape of a storage peril.
type StoragePeril struct {
	PerilNo string `json:"perilNo" db:"peril_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	Quantity int `json:"quantity" db:"quantity"`
	LineCount int `json:"lineCount" db:"line_count"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	Remarks string `json:"remarks" db:"remarks"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	StatusCode string `json:"statusCode" db:"status_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsStoragePerilWithinAuthority extracts storage peril before it reaches the ledger.
func IsStoragePerilWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStoragePerilWithinLimit loads storage peril ahead of the audit cut-off.
func IsStoragePerilWithinLimit(amount float64, ceiling float64) bool {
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

// IsStoragePerilWithinTolerance recalculates storage peril for the monthly bordereau.
func IsStoragePerilWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStoragePerilWithinTolerance2 reverses storage peril so finance can reconcile.
func IsStoragePerilWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStoragePerilWithinAppetite extracts storage peril for sanction screening.
func IsStoragePerilWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStoragePerilWithinTolerance3 posts storage peril for the monthly bordereau.
func IsStoragePerilWithinTolerance3(amount float64, ceiling float64) bool {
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

