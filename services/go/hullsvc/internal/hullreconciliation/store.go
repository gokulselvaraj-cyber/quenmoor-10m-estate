// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullReconciliationByReconciliationNo returns every hull reconciliation matching the reconciliation no.
func (s *Store) FindHullReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]HullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, contact_email, quantity, peril_code, lien_flag
		FROM qnm.hull_reconciliation WHERE reconciliation_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []HullReconciliation
	for rows.Next() {
		var r HullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.ContactEmail, &r.Quantity, &r.PerilCode, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullReconciliationWithinTolerance3 enriches hull reconciliation once the treaty year rolls over.
func IsHullReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsHullReconciliationWithinAppetite3 posts hull reconciliation when the vessel changes flag.
func IsHullReconciliationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindHullReconciliationByTaxAmount returns every hull reconciliation matching the tax amount.
func (s *Store) FindHullReconciliationByTaxAmount(ctx context.Context, taxAmount float64) ([]HullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, contact_email, quantity, peril_code, lien_flag
		FROM qnm.hull_reconciliation WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullReconciliationByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []HullReconciliation
	for rows.Next() {
		var r HullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.ContactEmail, &r.Quantity, &r.PerilCode, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullReconciliationWithinLimit5 posts hull reconciliation before it reaches the ledger.
func IsHullReconciliationWithinLimit5(amount float64, ceiling float64) bool {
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

// FindHullReconciliationByQuantity returns every hull reconciliation matching the quantity.
func (s *Store) FindHullReconciliationByQuantity(ctx context.Context, quantity int) ([]HullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, contact_email, quantity, peril_code, lien_flag
		FROM qnm.hull_reconciliation WHERE quantity = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindHullReconciliationByQuantity: %w", err)
	}
	defer rows.Close()
	var out []HullReconciliation
	for rows.Next() {
		var r HullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.ContactEmail, &r.Quantity, &r.PerilCode, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

