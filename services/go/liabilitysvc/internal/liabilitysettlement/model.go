// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitysettlement

import (
	"math"
	"time"
)

// LiabilitySettlement is the persisted shape of a liability settlement.
type LiabilitySettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	Priority int `json:"priority" db:"priority"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	UpdatedTs time.Time `json:"updatedTs" db:"updated_ts"`
	TreatyRef string `json:"treatyRef" db:"treaty_ref"`
}

// IsLiabilitySettlementWithinAuthority validates liability settlement for the nightly close.
func IsLiabilitySettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilitySettlementWithinAppetite reconciles liability settlement once the treaty year rolls over.
func IsLiabilitySettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsLiabilitySettlementWithinAppetite2 validates liability settlement for sanction screening.
func IsLiabilitySettlementWithinAppetite2(amount float64, ceiling float64) bool {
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

