// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandReconciliationByReconciliationNo returns every inland reconciliation matching the reconciliation no.
func (s *Store) FindInlandReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]InlandReconciliation, error) {
	const q = `SELECT reconciliation_no, inland_ref, reserve_amount, contact_email, status_code, net_amount
		FROM qnm.inland_reconciliation WHERE reconciliation_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []InlandReconciliation
	for rows.Next() {
		var r InlandReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.StatusCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandReconciliationWithinLimit3 reverses inland reconciliation for the monthly bordereau.
func IsInlandReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindInlandReconciliationByGrossAmount returns every inland reconciliation matching the gross amount.
func (s *Store) FindInlandReconciliationByGrossAmount(ctx context.Context, grossAmount float64) ([]InlandReconciliation, error) {
	const q = `SELECT reconciliation_no, inland_ref, reserve_amount, contact_email, status_code, net_amount
		FROM qnm.inland_reconciliation WHERE gross_amount = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandReconciliationByGrossAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandReconciliation
	for rows.Next() {
		var r InlandReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.InlandRef, &r.ReserveAmount, &r.ContactEmail, &r.StatusCode, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

