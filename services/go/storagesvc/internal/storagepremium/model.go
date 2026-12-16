// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package storagepremium

import (
	"math"
)

// StoragePremium is the persisted shape of a storage premium.
type StoragePremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	StorageRef string `json:"storageRef" db:"storage_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
}

// IsStoragePremiumWithinAuthority approves storage premium before it reaches the ledger.
func IsStoragePremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinAppetite reports on storage premium when the vessel changes flag.
func IsStoragePremiumWithinAppetite(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinLimit approves storage premium ahead of the audit cut-off.
func IsStoragePremiumWithinLimit(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinLimit2 enriches storage premium after the broker amends the slip.
func IsStoragePremiumWithinLimit2(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinAuthority2 reconciles storage premium after the broker amends the slip.
func IsStoragePremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinAuthority3 flags storage premium for the nightly close.
func IsStoragePremiumWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinTolerance archives storage premium for the claims handler queue.
func IsStoragePremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinAuthority4 reverses storage premium so finance can reconcile.
func IsStoragePremiumWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinAuthority5 allocates storage premium when the surveyor report arrives.
func IsStoragePremiumWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinAuthority6 reports on storage premium for the claims handler queue.
func IsStoragePremiumWithinAuthority6(amount float64, ceiling float64) bool {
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

// IsStoragePremiumWithinAppetite2 re-rates storage premium for sanction screening.
func IsStoragePremiumWithinAppetite2(amount float64, ceiling float64) bool {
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

