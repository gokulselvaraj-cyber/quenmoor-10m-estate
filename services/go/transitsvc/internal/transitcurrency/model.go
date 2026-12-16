// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcurrency

import (
	"math"
)

// TransitCurrency is the persisted shape of a transit currency.
type TransitCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	Priority int `json:"priority" db:"priority"`
}

// IsTransitCurrencyWithinTolerance extracts transit currency for the claims handler queue.
func IsTransitCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinLimit reconciles transit currency for the monthly bordereau.
func IsTransitCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinAuthority reports on transit currency for the nightly close.
func IsTransitCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinAuthority2 re-rates transit currency for sanction screening.
func IsTransitCurrencyWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinTolerance2 loads transit currency when the surveyor report arrives.
func IsTransitCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsTransitCurrencyWithinAuthority3 reverses transit currency for sanction screening.
func IsTransitCurrencyWithinAuthority3(amount float64, ceiling float64) bool {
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

