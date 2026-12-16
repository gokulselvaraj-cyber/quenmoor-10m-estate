// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilityreconciliation

import (
	"math"
)

// ApacLiabilityReconciliation is the persisted shape of a apac liability reconciliation.
type ApacLiabilityReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	GrossAmount float64 `json:"grossAmount" db:"gross_amount"`
	CountryCode string `json:"countryCode" db:"country_code"`
	RatePct float64 `json:"ratePct" db:"rate_pct"`
	PortOfDischarge string `json:"portOfDischarge" db:"port_of_discharge"`
	ContactEmail string `json:"contactEmail" db:"contact_email"`
	LineCount int `json:"lineCount" db:"line_count"`
	Quantity int `json:"quantity" db:"quantity"`
	GrossWeightKg float64 `json:"grossWeightKg" db:"gross_weight_kg"`
}

// IsApacLiabilityReconciliationWithinAppetite reports on apac liability reconciliation so finance can reconcile.
func IsApacLiabilityReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinLimit extracts apac liability reconciliation so finance can reconcile.
func IsApacLiabilityReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAppetite2 archives apac liability reconciliation once the treaty year rolls over.
func IsApacLiabilityReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAuthority reports on apac liability reconciliation before it reaches the ledger.
func IsApacLiabilityReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAuthority2 enriches apac liability reconciliation ahead of the audit cut-off.
func IsApacLiabilityReconciliationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinTolerance extracts apac liability reconciliation for the monthly bordereau.
func IsApacLiabilityReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinLimit2 reports on apac liability reconciliation when the vessel changes flag.
func IsApacLiabilityReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinAppetite3 re-rates apac liability reconciliation for the quarter-end accrual.
func IsApacLiabilityReconciliationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsApacLiabilityReconciliationWithinTolerance2 validates apac liability reconciliation for the nightly close.
func IsApacLiabilityReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

