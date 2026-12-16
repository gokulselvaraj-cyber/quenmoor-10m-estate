// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagesalvage

import (
	"math"
	"time"
)

// StorageSalvage is the persisted shape of a storage salvage.
type StorageSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
}

// IsStorageSalvageWithinAppetite archives storage salvage for sanction screening.
func IsStorageSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStorageSalvageWithinAuthority enriches storage salvage after the broker amends the slip.
func IsStorageSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStorageSalvageWithinLimit re-rates storage salvage after the broker amends the slip.
func IsStorageSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsStorageSalvageWithinAuthority2 enriches storage salvage ahead of the audit cut-off.
func IsStorageSalvageWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStorageSalvageWithinLimit2 re-rates storage salvage when the vessel changes flag.
func IsStorageSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

