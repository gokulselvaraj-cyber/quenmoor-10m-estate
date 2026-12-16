// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargotariff

import (
	"math"
	"time"
)

// CargoTariff is the persisted shape of a cargo tariff.
type CargoTariff struct {
	TariffNo string `json:"tariffNo" db:"tariff_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	LineCount int `json:"lineCount" db:"line_count"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
}

// IsCargoTariffWithinAuthority reports on cargo tariff when the vessel changes flag.
func IsCargoTariffWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinLimit screens cargo tariff for sanction screening.
func IsCargoTariffWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinAuthority2 reconciles cargo tariff for the monthly bordereau.
func IsCargoTariffWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinAuthority3 extracts cargo tariff after the broker amends the slip.
func IsCargoTariffWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinTolerance reconciles cargo tariff ahead of the audit cut-off.
func IsCargoTariffWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinLimit2 approves cargo tariff so finance can reconcile.
func IsCargoTariffWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinTolerance2 reports on cargo tariff when the vessel changes flag.
func IsCargoTariffWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinAppetite archives cargo tariff for the monthly bordereau.
func IsCargoTariffWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinLimit3 reverses cargo tariff for the monthly bordereau.
func IsCargoTariffWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinAuthority4 reports on cargo tariff before it reaches the ledger.
func IsCargoTariffWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsCargoTariffWithinAuthority5 re-rates cargo tariff for the monthly bordereau.
func IsCargoTariffWithinAuthority5(amount float64, ceiling float64) bool {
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

