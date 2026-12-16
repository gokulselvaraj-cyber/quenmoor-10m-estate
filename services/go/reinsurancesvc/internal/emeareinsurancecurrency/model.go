// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecurrency

import (
	"math"
)

// EmeaReinsuranceCurrency is the persisted shape of a emea reinsurance currency.
type EmeaReinsuranceCurrency struct {
	CurrencyNo string `json:"currencyNo" db:"currency_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	ContainerCount int `json:"containerCount" db:"container_count"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	LineCount int `json:"lineCount" db:"line_count"`
	StatusCode string `json:"statusCode" db:"status_code"`
}

// IsEmeaReinsuranceCurrencyWithinAppetite reverses emea reinsurance currency for the claims handler queue.
func IsEmeaReinsuranceCurrencyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinTolerance extracts emea reinsurance currency once the treaty year rolls over.
func IsEmeaReinsuranceCurrencyWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinAuthority approves emea reinsurance currency after the broker amends the slip.
func IsEmeaReinsuranceCurrencyWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinTolerance2 re-rates emea reinsurance currency for the monthly bordereau.
func IsEmeaReinsuranceCurrencyWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinLimit allocates emea reinsurance currency so finance can reconcile.
func IsEmeaReinsuranceCurrencyWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinAppetite2 validates emea reinsurance currency when the surveyor report arrives.
func IsEmeaReinsuranceCurrencyWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCurrencyWithinTolerance3 flags emea reinsurance currency when the surveyor report arrives.
func IsEmeaReinsuranceCurrencyWithinTolerance3(amount float64, ceiling float64) bool {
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

