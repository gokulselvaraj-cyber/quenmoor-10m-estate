// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitsettlement

import (
	"math"
	"time"
)

// TransitSettlement is the persisted shape of a transit settlement.
type TransitSettlement struct {
	SettlementNo string `json:"settlementNo" db:"settlement_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	Remarks string `json:"remarks" db:"remarks"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	CountryCode string `json:"countryCode" db:"country_code"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	Priority int `json:"priority" db:"priority"`
}

// IsTransitSettlementWithinAuthority reconciles transit settlement before it reaches the ledger.
func IsTransitSettlementWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitSettlementWithinAppetite approves transit settlement for the nightly close.
func IsTransitSettlementWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitSettlementWithinAuthority2 loads transit settlement before it reaches the ledger.
func IsTransitSettlementWithinAuthority2(amount float64, ceiling float64) bool {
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

