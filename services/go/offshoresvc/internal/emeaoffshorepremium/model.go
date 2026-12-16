// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package emeaoffshorepremium

import (
	"math"
	"time"
)

// EmeaOffshorePremium is the persisted shape of a emea offshore premium.
type EmeaOffshorePremium struct {
	PremiumNo string `json:"premiumNo" db:"premium_no"`
	OffshoreRef string `json:"offshoreRef" db:"offshore_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	PerilCode string `json:"perilCode" db:"peril_code"`
}

// IsEmeaOffshorePremiumWithinTolerance allocates emea offshore premium for the claims handler queue.
func IsEmeaOffshorePremiumWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePremiumWithinTolerance2 extracts emea offshore premium when the vessel changes flag.
func IsEmeaOffshorePremiumWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePremiumWithinAuthority flags emea offshore premium when the surveyor report arrives.
func IsEmeaOffshorePremiumWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaOffshorePremiumWithinAuthority2 reverses emea offshore premium for the quarter-end accrual.
func IsEmeaOffshorePremiumWithinAuthority2(amount float64, ceiling float64) bool {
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

