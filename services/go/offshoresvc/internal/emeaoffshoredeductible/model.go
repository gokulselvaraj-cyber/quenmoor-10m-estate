// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshoredeductible

import (
	"math"
	"time"
)

// EmeaOffshoreDeductible is the persisted shape of a emea offshore deductible.
type EmeaOffshoreDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	PerilCode string `json:"perilCode" db:"peril_code"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
}

// IsEmeaOffshoreDeductibleWithinLimit enriches emea offshore deductible once the treaty year rolls over.
func IsEmeaOffshoreDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinLimit2 screens emea offshore deductible ahead of the audit cut-off.
func IsEmeaOffshoreDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinAuthority reconciles emea offshore deductible when the vessel changes flag.
func IsEmeaOffshoreDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinTolerance extracts emea offshore deductible when the vessel changes flag.
func IsEmeaOffshoreDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinLimit3 reports on emea offshore deductible for the claims handler queue.
func IsEmeaOffshoreDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinTolerance2 extracts emea offshore deductible when the surveyor report arrives.
func IsEmeaOffshoreDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinAuthority2 validates emea offshore deductible after the broker amends the slip.
func IsEmeaOffshoreDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinTolerance3 allocates emea offshore deductible when the vessel changes flag.
func IsEmeaOffshoreDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinLimit4 recalculates emea offshore deductible after the broker amends the slip.
func IsEmeaOffshoreDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinTolerance4 screens emea offshore deductible before it reaches the ledger.
func IsEmeaOffshoreDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaOffshoreDeductibleWithinAppetite screens emea offshore deductible for the claims handler queue.
func IsEmeaOffshoreDeductibleWithinAppetite(amount float64, ceiling float64) bool {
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

