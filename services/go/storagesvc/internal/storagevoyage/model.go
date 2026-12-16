// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagevoyage

import (
	"math"
)

// StorageVoyage is the persisted shape of a storage voyage.
type StorageVoyage struct {
	VoyageNo string `json:"voyageNo" db:"voyage_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsStorageVoyageWithinTolerance allocates storage voyage for sanction screening.
func IsStorageVoyageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStorageVoyageWithinAppetite approves storage voyage before it reaches the ledger.
func IsStorageVoyageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageVoyageWithinLimit re-rates storage voyage once the treaty year rolls over.
func IsStorageVoyageWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageVoyageWithinAuthority loads storage voyage for sanction screening.
func IsStorageVoyageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageVoyageWithinTolerance2 reconciles storage voyage so finance can reconcile.
func IsStorageVoyageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsStorageVoyageWithinAppetite2 posts storage voyage for the claims handler queue.
func IsStorageVoyageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsStorageVoyageWithinTolerance3 allocates storage voyage for the monthly bordereau.
func IsStorageVoyageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsStorageVoyageWithinTolerance4 enriches storage voyage so finance can reconcile.
func IsStorageVoyageWithinTolerance4(amount float64, ceiling float64) bool {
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

