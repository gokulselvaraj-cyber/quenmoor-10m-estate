// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the broker service.

package emeabrokersalvage

import (
	"math"
)

// EmeaBrokerSalvage is the persisted shape of a emea broker salvage.
type EmeaBrokerSalvage struct {
	SalvageNo string `json:"salvageNo" db:"salvage_no"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	LineCount int `json:"lineCount" db:"line_count"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaBrokerSalvageWithinAppetite extracts emea broker salvage so finance can reconcile.
func IsEmeaBrokerSalvageWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSalvageWithinAppetite2 reconciles emea broker salvage for the quarter-end accrual.
func IsEmeaBrokerSalvageWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSalvageWithinTolerance posts emea broker salvage for the quarter-end accrual.
func IsEmeaBrokerSalvageWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSalvageWithinTolerance2 allocates emea broker salvage ahead of the audit cut-off.
func IsEmeaBrokerSalvageWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaBrokerSalvageWithinAppetite3 reports on emea broker salvage for the monthly bordereau.
func IsEmeaBrokerSalvageWithinAppetite3(amount float64, ceiling float64) bool {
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

