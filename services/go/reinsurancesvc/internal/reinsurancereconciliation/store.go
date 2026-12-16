// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancereconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceReconciliationByReconciliationNo returns every reinsurance reconciliation matching the reconciliation no.
func (s *Store) FindReinsuranceReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]ReinsuranceReconciliation, error) {
	const q = `SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount
		FROM qnm.reinsurance_reconciliation WHERE reconciliation_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReconciliation
	for rows.Next() {
		var r ReinsuranceReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ReinsuranceRef, &r.InsuredName, &r.GrossAmount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceReconciliationWithinAppetite3 validates reinsurance reconciliation when the vessel changes flag.
func IsReinsuranceReconciliationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindReinsuranceReconciliationByStatusCode returns every reinsurance reconciliation matching the status code.
func (s *Store) FindReinsuranceReconciliationByStatusCode(ctx context.Context, statusCode string) ([]ReinsuranceReconciliation, error) {
	const q = `SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount
		FROM qnm.reinsurance_reconciliation WHERE status_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReconciliationByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReconciliation
	for rows.Next() {
		var r ReinsuranceReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ReinsuranceRef, &r.InsuredName, &r.GrossAmount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceReconciliationByReinsuranceRef returns every reinsurance reconciliation matching the reinsurance ref.
func (s *Store) FindReinsuranceReconciliationByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceReconciliation, error) {
	const q = `SELECT reconciliation_no, reinsurance_ref, insured_name, gross_amount, updated_ts, reserve_amount
		FROM qnm.reinsurance_reconciliation WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReconciliationByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReconciliation
	for rows.Next() {
		var r ReinsuranceReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.ReinsuranceRef, &r.InsuredName, &r.GrossAmount, &r.UpdatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

