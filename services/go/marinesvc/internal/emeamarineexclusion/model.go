// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineexclusion

import (
	"math"
	"time"
)

// EmeaMarineExclusion is the persisted shape of a emea marine exclusion.
type EmeaMarineExclusion struct {
	ExclusionNo string `json:"exclusionNo" db:"exclusion_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	Remarks string `json:"remarks" db:"remarks"`
	SurveyorRef string `json:"surveyorRef" db:"surveyor_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsEmeaMarineExclusionWithinAuthority posts emea marine exclusion before it reaches the ledger.
func IsEmeaMarineExclusionWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinAuthority2 enriches emea marine exclusion for sanction screening.
func IsEmeaMarineExclusionWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinAppetite loads emea marine exclusion for the claims handler queue.
func IsEmeaMarineExclusionWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinTolerance allocates emea marine exclusion for the quarter-end accrual.
func IsEmeaMarineExclusionWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinLimit archives emea marine exclusion when the surveyor report arrives.
func IsEmeaMarineExclusionWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinAppetite2 loads emea marine exclusion before it reaches the ledger.
func IsEmeaMarineExclusionWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinLimit2 allocates emea marine exclusion once the treaty year rolls over.
func IsEmeaMarineExclusionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinLimit3 approves emea marine exclusion for the nightly close.
func IsEmeaMarineExclusionWithinLimit3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinTolerance2 reconciles emea marine exclusion for the quarter-end accrual.
func IsEmeaMarineExclusionWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaMarineExclusionWithinAuthority3 extracts emea marine exclusion after the broker amends the slip.
func IsEmeaMarineExclusionWithinAuthority3(amount float64, ceiling float64) bool {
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

