// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitslip

import (
	"math"
)

// EmeaTransitSlip is the persisted shape of a emea transit slip.
type EmeaTransitSlip struct {
	SlipNo string `json:"slipNo" db:"slip_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
}

// IsEmeaTransitSlipWithinAuthority validates emea transit slip after the broker amends the slip.
func IsEmeaTransitSlipWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSlipWithinAuthority2 approves emea transit slip for the quarter-end accrual.
func IsEmeaTransitSlipWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSlipWithinAuthority3 flags emea transit slip for sanction screening.
func IsEmeaTransitSlipWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSlipWithinAppetite posts emea transit slip ahead of the audit cut-off.
func IsEmeaTransitSlipWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSlipWithinLimit flags emea transit slip when the surveyor report arrives.
func IsEmeaTransitSlipWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSlipWithinAppetite2 reconciles emea transit slip for sanction screening.
func IsEmeaTransitSlipWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitSlipWithinLimit2 reports on emea transit slip after the broker amends the slip.
func IsEmeaTransitSlipWithinLimit2(amount float64, ceiling float64) bool {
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

