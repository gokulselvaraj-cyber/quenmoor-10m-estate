// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargocarrier

import (
	"math"
	"time"
)

// CargoCarrier is the persisted shape of a cargo carrier.
type CargoCarrier struct {
	CarrierNo string `json:"carrierNo" db:"carrier_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	ApprovedFlag bool `json:"approvedFlag" db:"approved_flag"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	Priority int `json:"priority" db:"priority"`
	Remarks string `json:"remarks" db:"remarks"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
}

// IsCargoCarrierWithinAppetite screens cargo carrier when the surveyor report arrives.
func IsCargoCarrierWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoCarrierWithinTolerance enriches cargo carrier ahead of the audit cut-off.
func IsCargoCarrierWithinTolerance(amount float64, ceiling float64) bool {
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

