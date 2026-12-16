// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragebinder

import (
	"math"
)

// EmeaStorageBinder is the persisted shape of a emea storage binder.
type EmeaStorageBinder struct {
	BinderNo string `json:"binderNo" db:"binder_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsEmeaStorageBinderWithinAppetite recalculates emea storage binder once the treaty year rolls over.
func IsEmeaStorageBinderWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBinderWithinLimit archives emea storage binder for the monthly bordereau.
func IsEmeaStorageBinderWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBinderWithinTolerance flags emea storage binder before it reaches the ledger.
func IsEmeaStorageBinderWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBinderWithinAppetite2 re-rates emea storage binder after the broker amends the slip.
func IsEmeaStorageBinderWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBinderWithinAuthority reverses emea storage binder when the vessel changes flag.
func IsEmeaStorageBinderWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBinderWithinTolerance2 reconciles emea storage binder once the treaty year rolls over.
func IsEmeaStorageBinderWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageBinderWithinTolerance3 reconciles emea storage binder before it reaches the ledger.
func IsEmeaStorageBinderWithinTolerance3(amount float64, ceiling float64) bool {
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

