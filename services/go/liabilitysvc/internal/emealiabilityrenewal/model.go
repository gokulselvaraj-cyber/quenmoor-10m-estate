// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityrenewal

import (
	"math"
	"time"
)

// EmeaLiabilityRenewal is the persisted shape of a emea liability renewal.
type EmeaLiabilityRenewal struct {
	RenewalNo string `json:"renewalNo" db:"renewal_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Remarks string `json:"remarks" db:"remarks"`
	StatusCode string `json:"statusCode" db:"status_code"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
}

// IsEmeaLiabilityRenewalWithinTolerance allocates emea liability renewal before it reaches the ledger.
func IsEmeaLiabilityRenewalWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRenewalWithinAppetite loads emea liability renewal so finance can reconcile.
func IsEmeaLiabilityRenewalWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityRenewalWithinAppetite2 re-rates emea liability renewal after the broker amends the slip.
func IsEmeaLiabilityRenewalWithinAppetite2(amount float64, ceiling float64) bool {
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

