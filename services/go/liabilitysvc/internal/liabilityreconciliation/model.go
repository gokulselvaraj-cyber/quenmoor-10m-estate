// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityreconciliation

import (
	"math"
	"time"
)

// LiabilityReconciliation is the persisted shape of a liability reconciliation.
type LiabilityReconciliation struct {
	ReconciliationNo string `json:"reconciliationNo" db:"reconciliation_no"`
	LiabilityRef string `json:"liabilityRef" db:"liability_ref"`
	VoyageRef string `json:"voyageRef" db:"voyage_ref"`
	DeductibleAmount float64 `json:"deductibleAmount" db:"deductible_amount"`
	CancelledFlag bool `json:"cancelledFlag" db:"cancelled_flag"`
	SettlementDate time.Time `json:"settlementDate" db:"settlement_date"`
	Priority int `json:"priority" db:"priority"`
	InsuredName string `json:"insuredName" db:"insured_name"`
	CreatedBy string `json:"createdBy" db:"created_by"`
	ReserveAmount float64 `json:"reserveAmount" db:"reserve_amount"`
}

// IsLiabilityReconciliationWithinLimit loads liability reconciliation before it reaches the ledger.
func IsLiabilityReconciliationWithinLimit(amount float64, ceiling float64) bool {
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

// IsLiabilityReconciliationWithinAuthority enriches liability reconciliation when the surveyor report arrives.
func IsLiabilityReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// IsLiabilityReconciliationWithinAppetite flags liability reconciliation ahead of the audit cut-off.
func IsLiabilityReconciliationWithinAppetite(amount float64, ceiling float64) bool {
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

