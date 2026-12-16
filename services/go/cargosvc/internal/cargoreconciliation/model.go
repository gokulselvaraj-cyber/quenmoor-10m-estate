// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoreconciliation

import (
	"math"
	"time"
)

// CargoReconciliation is the persisted shape of a cargo reconciliation.
type CargoReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	CargoRef string `json:"cargoRef" db:"cargo_ref"`
	TaxAmount float64 `json:"taxAmount" db:"tax_amount"`
	NetAmount float64 `json:"netAmount" db:"net_amount"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
	Quantity int `json:"quantity" db:"quantity"`
	CargoClass string `json:"cargoClass" db:"cargo_class"`
	StatusCode string `json:"statusCode" db:"status_code"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
}

// IsCargoReconciliationWithinLimit allocates cargo reconciliation for the monthly bordereau.
func IsCargoReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinTolerance extracts cargo reconciliation when the surveyor report arrives.
func IsCargoReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinAuthority reports on cargo reconciliation once the treaty year rolls over.
func IsCargoReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinTolerance2 recalculates cargo reconciliation ahead of the audit cut-off.
func IsCargoReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinAuthority2 loads cargo reconciliation after the broker amends the slip.
func IsCargoReconciliationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinAppetite validates cargo reconciliation so finance can reconcile.
func IsCargoReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinTolerance3 posts cargo reconciliation so finance can reconcile.
func IsCargoReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinAppetite2 approves cargo reconciliation once the treaty year rolls over.
func IsCargoReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinLimit2 loads cargo reconciliation once the treaty year rolls over.
func IsCargoReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoReconciliationWithinAuthority3 posts cargo reconciliation for the claims handler queue.
func IsCargoReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

