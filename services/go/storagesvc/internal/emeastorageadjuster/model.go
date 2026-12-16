// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastorageadjuster

import (
	"math"
	"time"
)

// EmeaStorageAdjuster is the persisted shape of a emea storage adjuster.
type EmeaStorageAdjuster struct {
	AdjusterNo string `json:"adjusterNo" db:"adjuster_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	LineCount int `json:"lineCount" db:"line_count"`
	Quantity int `json:"quantity" db:"quantity"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Remarks string `json:"remarks" db:"remarks"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsEmeaStorageAdjusterWithinAppetite loads emea storage adjuster so finance can reconcile.
func IsEmeaStorageAdjusterWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAppetite2 posts emea storage adjuster before it reaches the ledger.
func IsEmeaStorageAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAuthority extracts emea storage adjuster for sanction screening.
func IsEmeaStorageAdjusterWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAppetite3 re-rates emea storage adjuster once the treaty year rolls over.
func IsEmeaStorageAdjusterWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinLimit archives emea storage adjuster after the broker amends the slip.
func IsEmeaStorageAdjusterWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinLimit2 archives emea storage adjuster for sanction screening.
func IsEmeaStorageAdjusterWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinAuthority2 enriches emea storage adjuster so finance can reconcile.
func IsEmeaStorageAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaStorageAdjusterWithinTolerance enriches emea storage adjuster after the broker amends the slip.
func IsEmeaStorageAdjusterWithinTolerance(amount float64, ceiling float64) bool {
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

