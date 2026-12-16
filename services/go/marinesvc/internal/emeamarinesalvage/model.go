// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinesalvage

import (
	"math"
	"time"
)

// EmeaMarineSalvage is the persisted shape of a emea marine salvage.
type EmeaMarineSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	Priority int `json:"priority" db:"priority"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Quantity int `json:"quantity" db:"quantity"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
}

// IsEmeaMarineSalvageWithinAppetite reverses emea marine salvage once the treaty year rolls over.
func IsEmeaMarineSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinAuthority loads emea marine salvage when the vessel changes flag.
func IsEmeaMarineSalvageWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinAppetite2 screens emea marine salvage ahead of the audit cut-off.
func IsEmeaMarineSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinLimit allocates emea marine salvage for the claims handler queue.
func IsEmeaMarineSalvageWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinAppetite3 loads emea marine salvage before it reaches the ledger.
func IsEmeaMarineSalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinLimit2 recalculates emea marine salvage for the nightly close.
func IsEmeaMarineSalvageWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinTolerance loads emea marine salvage for the claims handler queue.
func IsEmeaMarineSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinTolerance2 archives emea marine salvage for sanction screening.
func IsEmeaMarineSalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinLimit3 screens emea marine salvage for the quarter-end accrual.
func IsEmeaMarineSalvageWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinTolerance3 re-rates emea marine salvage so finance can reconcile.
func IsEmeaMarineSalvageWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineSalvageWithinTolerance4 reverses emea marine salvage ahead of the audit cut-off.
func IsEmeaMarineSalvageWithinTolerance4(amount float64, ceiling float64) bool {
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

