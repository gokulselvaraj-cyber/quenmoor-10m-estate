// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityReconciliationByReconciliationNo returns every liability reconciliation matching the reconciliation no.
func (s *Store) FindLiabilityReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]LiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, voyage_ref, deductible_amount, cancelled_flag, settlement_date
		FROM qnm.liability_reconciliation WHERE reconciliation_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReconciliation
	for rows.Next() {
		var r LiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.VoyageRef, &r.DeductibleAmount, &r.CancelledFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityReconciliationByPriority returns every liability reconciliation matching the priority.
func (s *Store) FindLiabilityReconciliationByPriority(ctx context.Context, priority int) ([]LiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, voyage_ref, deductible_amount, cancelled_flag, settlement_date
		FROM qnm.liability_reconciliation WHERE priority = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityReconciliationByPriority: %w", err)
	}
	defer rows.Close()
	var out []LiabilityReconciliation
	for rows.Next() {
		var r LiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.VoyageRef, &r.DeductibleAmount, &r.CancelledFlag, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityReconciliationWithinAuthority2 reports on liability reconciliation before it reaches the ledger.
func IsLiabilityReconciliationWithinAuthority2(amount float64, ceiling float64) bool {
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

// IsLiabilityReconciliationWithinAppetite2 reports on liability reconciliation for the claims handler queue.
func IsLiabilityReconciliationWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityReconciliationWithinLimit2 loads liability reconciliation ahead of the audit cut-off.
func IsLiabilityReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// IsLiabilityReconciliationWithinAuthority3 screens liability reconciliation for the quarter-end accrual.
func IsLiabilityReconciliationWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsLiabilityReconciliationWithinTolerance allocates liability reconciliation for the quarter-end accrual.
func IsLiabilityReconciliationWithinTolerance(amount float64, ceiling float64) bool {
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

