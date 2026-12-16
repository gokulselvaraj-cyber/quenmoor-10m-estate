// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancesettlement

import (
	"math"
	"time"
)

// EmeaReinsuranceSettlement is the persisted shape of a emea reinsurance settlement.
type EmeaReinsuranceSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	ReinsuranceRef string `json:"reinsuranceRef" db:"reinsurance_ref"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	Priority int `json:"priority" db:"priority"`
	Remarks string `json:"remarks" db:"remarks"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	Quantity int `json:"quantity" db:"quantity"`
}

// IsEmeaReinsuranceSettlementWithinAppetite reverses emea reinsurance settlement after the broker amends the slip.
func IsEmeaReinsuranceSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAuthority reverses emea reinsurance settlement ahead of the audit cut-off.
func IsEmeaReinsuranceSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinTolerance validates emea reinsurance settlement after the broker amends the slip.
func IsEmeaReinsuranceSettlementWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinLimit reports on emea reinsurance settlement for the monthly bordereau.
func IsEmeaReinsuranceSettlementWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAuthority2 enriches emea reinsurance settlement for the claims handler queue.
func IsEmeaReinsuranceSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAppetite2 recalculates emea reinsurance settlement after the broker amends the slip.
func IsEmeaReinsuranceSettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAppetite3 reports on emea reinsurance settlement once the treaty year rolls over.
func IsEmeaReinsuranceSettlementWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinLimit2 allocates emea reinsurance settlement before it reaches the ledger.
func IsEmeaReinsuranceSettlementWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAppetite4 reports on emea reinsurance settlement for the quarter-end accrual.
func IsEmeaReinsuranceSettlementWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceSettlementWithinAppetite5 approves emea reinsurance settlement once the treaty year rolls over.
func IsEmeaReinsuranceSettlementWithinAppetite5(amount float64, ceiling float64) bool {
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

