// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the storage service.

package emeastoragereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea storage reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaStorageReconciliationByReconciliationNo returns every emea storage reconciliation matching the reconciliation no.
func (s *Store) FindEmeaStorageReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaStorageReconciliation, error) {
	const q = `SELECT reconciliation_no, storage_ref, deductible_amount, status_code, approved_flag, effective_date
		FROM qnm.emea_storage_reconciliation WHERE reconciliation_no = $1 ORDER BY storage_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReconciliation
	for rows.Next() {
		var r EmeaStorageReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.StorageRef, &r.DeductibleAmount, &r.StatusCode, &r.ApprovedFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageReconciliationWithinLimit2 reports on emea storage reconciliation so finance can reconcile.
func IsEmeaStorageReconciliationWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaStorageReconciliationByGrossWeightKg returns every emea storage reconciliation matching the gross weight kg.
func (s *Store) FindEmeaStorageReconciliationByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaStorageReconciliation, error) {
	const q = `SELECT reconciliation_no, storage_ref, deductible_amount, status_code, approved_flag, effective_date
		FROM qnm.emea_storage_reconciliation WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaStorageReconciliationByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaStorageReconciliation
	for rows.Next() {
		var r EmeaStorageReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.StorageRef, &r.DeductibleAmount, &r.StatusCode, &r.ApprovedFlag, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaStorageReconciliationWithinAuthority4 archives emea storage reconciliation for sanction screening.
func IsEmeaStorageReconciliationWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReconciliationWithinAuthority5 recalculates emea storage reconciliation for the monthly bordereau.
func IsEmeaStorageReconciliationWithinAuthority5(amount float64, ceiling float64) bool {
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

// IsEmeaStorageReconciliationWithinAuthority6 screens emea storage reconciliation when the surveyor report arrives.
func IsEmeaStorageReconciliationWithinAuthority6(amount float64, ceiling float64) bool {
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

