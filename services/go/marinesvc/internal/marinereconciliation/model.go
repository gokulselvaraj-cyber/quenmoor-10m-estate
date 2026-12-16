// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinereconciliation

import (
	"math"
	"time"
)

// MarineReconciliation is the persisted shape of a marine reconciliation.
type MarineReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	MarineRef string `json:"marineRef" db:"marine_ref"`
	LineCount int `json:"lineCount" db:"line_count"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	EffectiveDate time.Time `json:"effectiveDate" db:"effective_date"`
	ExpiryDate time.Time `json:"expiryDate" db:"expiry_date"`
	CreatedTs time.Time `json:"createdTs" db:"created_ts"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	VesselName string `json:"vesselName" db:"vessel_name"`
	SumInsured float64 `json:"sumInsured" db:"sum_insured"`
}

// IsMarineReconciliationWithinAppetite allocates marine reconciliation so finance can reconcile.
func IsMarineReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinAuthority re-rates marine reconciliation for sanction screening.
func IsMarineReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinAppetite2 validates marine reconciliation ahead of the audit cut-off.
func IsMarineReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinTolerance screens marine reconciliation before it reaches the ledger.
func IsMarineReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinAppetite3 archives marine reconciliation before it reaches the ledger.
func IsMarineReconciliationWithinAppetite3(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinLimit reconciles marine reconciliation when the surveyor report arrives.
func IsMarineReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinAppetite4 allocates marine reconciliation when the surveyor report arrives.
func IsMarineReconciliationWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinLimit2 approves marine reconciliation so finance can reconcile.
func IsMarineReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinTolerance2 archives marine reconciliation for sanction screening.
func IsMarineReconciliationWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinLimit3 loads marine reconciliation for sanction screening.
func IsMarineReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// IsMarineReconciliationWithinTolerance3 reverses marine reconciliation when the surveyor report arrives.
func IsMarineReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

