// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitydeductible

import (
	"math"
	"time"
)

// EmeaLiabilityDeductible is the persisted shape of a emea liability deductible.
type EmeaLiabilityDeductible struct {
	DeductibleNo string `json:"deductibleNo" db:"deductible_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	Priority int `json:"priority" db:"priority"`
	Quantity int `json:"quantity" db:"quantity"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CountryCode string `json:"countryCode" db:"country_code"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaLiabilityDeductibleWithinLimit recalculates emea liability deductible after the broker amends the slip.
func IsEmeaLiabilityDeductibleWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityDeductibleWithinLimit2 reports on emea liability deductible after the broker amends the slip.
func IsEmeaLiabilityDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityDeductibleWithinLimit3 posts emea liability deductible for the claims handler queue.
func IsEmeaLiabilityDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

