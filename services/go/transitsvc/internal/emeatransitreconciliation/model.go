// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package emeatransitreconciliation

import (
	"math"
)

// EmeaTransitReconciliation is the persisted shape of a emea transit reconciliation.
type EmeaTransitReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	BrokerRef string `json:"brokerRef" db:"broker_ref"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	StatusCode string `json:"statusCode" db:"status_code"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
}

// IsEmeaTransitReconciliationWithinAppetite validates emea transit reconciliation once the treaty year rolls over.
func IsEmeaTransitReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinAppetite2 reconciles emea transit reconciliation when the surveyor report arrives.
func IsEmeaTransitReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinAuthority re-rates emea transit reconciliation for sanction screening.
func IsEmeaTransitReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinAppetite3 allocates emea transit reconciliation for the quarter-end accrual.
func IsEmeaTransitReconciliationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinAppetite4 extracts emea transit reconciliation for the nightly close.
func IsEmeaTransitReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinAuthority2 loads emea transit reconciliation for sanction screening.
func IsEmeaTransitReconciliationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinAppetite5 flags emea transit reconciliation for the claims handler queue.
func IsEmeaTransitReconciliationWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaTransitReconciliationWithinTolerance validates emea transit reconciliation when the vessel changes flag.
func IsEmeaTransitReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

