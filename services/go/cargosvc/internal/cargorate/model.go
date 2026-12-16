// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargorate

import (
	"math"
	"time"
)

// CargoRate is the persisted shape of a cargo rate.
type CargoRate struct {
	RateNo string `json:"rateNo" db:"rate_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CountryCode string `json:"countryCode" db:"country_code"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
}

// IsCargoRateWithinAuthority archives cargo rate for the quarter-end accrual.
func IsCargoRateWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinAppetite archives cargo rate for the claims handler queue.
func IsCargoRateWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinTolerance reconciles cargo rate for the monthly bordereau.
func IsCargoRateWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinLimit allocates cargo rate before it reaches the ledger.
func IsCargoRateWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinLimit2 re-rates cargo rate once the treaty year rolls over.
func IsCargoRateWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinAuthority2 loads cargo rate for the quarter-end accrual.
func IsCargoRateWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinLimit3 archives cargo rate for the monthly bordereau.
func IsCargoRateWithinLimit3(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinTolerance2 flags cargo rate for the monthly bordereau.
func IsCargoRateWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinAuthority3 recalculates cargo rate for the quarter-end accrual.
func IsCargoRateWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinTolerance3 flags cargo rate ahead of the audit cut-off.
func IsCargoRateWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsCargoRateWithinAppetite2 allocates cargo rate for the nightly close.
func IsCargoRateWithinAppetite2(amount float64, ceiling float64) bool {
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

