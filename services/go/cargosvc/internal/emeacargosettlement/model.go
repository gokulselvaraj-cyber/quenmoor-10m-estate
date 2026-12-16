// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargosettlement

import (
	"math"
	"time"
)

// EmeaCargoSettlement is the persisted shape of a emea cargo settlement.
type EmeaCargoSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
}

// IsEmeaCargoSettlementWithinAppetite reverses emea cargo settlement for the claims handler queue.
func IsEmeaCargoSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSettlementWithinAuthority validates emea cargo settlement for the nightly close.
func IsEmeaCargoSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSettlementWithinAppetite2 validates emea cargo settlement for sanction screening.
func IsEmeaCargoSettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSettlementWithinLimit flags emea cargo settlement for the quarter-end accrual.
func IsEmeaCargoSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSettlementWithinLimit2 reports on emea cargo settlement so finance can reconcile.
func IsEmeaCargoSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSettlementWithinLimit3 flags emea cargo settlement ahead of the audit cut-off.
func IsEmeaCargoSettlementWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSettlementWithinLimit4 validates emea cargo settlement after the broker amends the slip.
func IsEmeaCargoSettlementWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaCargoSettlementWithinAuthority2 reports on emea cargo settlement when the vessel changes flag.
func IsEmeaCargoSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

