// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinerecovery

import (
	"math"
	"time"
)

// EmeaMarineRecovery is the persisted shape of a emea marine recovery.
type EmeaMarineRecovery struct {
	RecoveryNo string `json:"recoveryNo" db:"recovery_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaMarineRecoveryWithinAppetite enriches emea marine recovery before it reaches the ledger.
func IsEmeaMarineRecoveryWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinAuthority validates emea marine recovery for sanction screening.
func IsEmeaMarineRecoveryWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinAuthority2 loads emea marine recovery when the vessel changes flag.
func IsEmeaMarineRecoveryWithinAuthority2(amount float64, ceiling float64) bool {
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

