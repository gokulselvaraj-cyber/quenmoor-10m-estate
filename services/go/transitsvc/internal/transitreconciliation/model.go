// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitreconciliation

import (
	"math"
	"time"
)

// TransitReconciliation is the persisted shape of a transit reconciliation.
type TransitReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	TransitRef string `json:"transitRef" db:"transit_ref"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	Remarks string `json:"remarks" db:"remarks"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	PortOfLoading string `json:"portOfLoading" db:"port_of_loading"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsTransitReconciliationWithinTolerance extracts transit reconciliation so finance can reconcile.
func IsTransitReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsTransitReconciliationWithinAuthority screens transit reconciliation before it reaches the ledger.
func IsTransitReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsTransitReconciliationWithinLimit enriches transit reconciliation for the monthly bordereau.
func IsTransitReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsTransitReconciliationWithinAppetite reconciles transit reconciliation when the surveyor report arrives.
func IsTransitReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsTransitReconciliationWithinLimit2 validates transit reconciliation when the vessel changes flag.
func IsTransitReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

