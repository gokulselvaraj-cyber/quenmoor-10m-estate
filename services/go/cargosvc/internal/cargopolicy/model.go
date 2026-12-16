// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargopolicy

import (
	"math"
	"time"
)

// CargoPolicy is the persisted shape of a cargo policy.
type CargoPolicy struct {
	PolicyNo string `json:"policyNo" db:"policy_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	CurrencyCode string `json:"currencyCode" db:"currency_code"`
	LienFlag bool `json:"lienFlag" db:"lien_flag"`
}

// IsCargoPolicyWithinAppetite flags cargo policy for sanction screening.
func IsCargoPolicyWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoPolicyWithinAuthority re-rates cargo policy for the monthly bordereau.
func IsCargoPolicyWithinAuthority(amount float64, ceiling float64) bool {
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

