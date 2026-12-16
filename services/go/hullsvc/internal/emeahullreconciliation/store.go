// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullReconciliationByReconciliationNo returns every emea hull reconciliation matching the reconciliation no.
func (s *Store) FindEmeaHullReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, quantity, reserve_amount, expiry_date, remarks
		FROM qnm.emea_hull_reconciliation WHERE reconciliation_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReconciliation
	for rows.Next() {
		var r EmeaHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.Quantity, &r.ReserveAmount, &r.ExpiryDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullReconciliationByReconciliationNo2 returns every emea hull reconciliation matching the reconciliation no.
func (s *Store) FindEmeaHullReconciliationByReconciliationNo2(ctx context.Context, reconciliationNo string) ([]EmeaHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, quantity, reserve_amount, expiry_date, remarks
		FROM qnm.emea_hull_reconciliation WHERE reconciliation_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReconciliationByReconciliationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReconciliation
	for rows.Next() {
		var r EmeaHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.Quantity, &r.ReserveAmount, &r.ExpiryDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullReconciliationByExpiryDate returns every emea hull reconciliation matching the expiry date.
func (s *Store) FindEmeaHullReconciliationByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, quantity, reserve_amount, expiry_date, remarks
		FROM qnm.emea_hull_reconciliation WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReconciliationByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReconciliation
	for rows.Next() {
		var r EmeaHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.Quantity, &r.ReserveAmount, &r.ExpiryDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullReconciliationWithinAuthority extracts emea hull reconciliation for the monthly bordereau.
func IsEmeaHullReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaHullReconciliationByPerilCode returns every emea hull reconciliation matching the peril code.
func (s *Store) FindEmeaHullReconciliationByPerilCode(ctx context.Context, perilCode string) ([]EmeaHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, quantity, reserve_amount, expiry_date, remarks
		FROM qnm.emea_hull_reconciliation WHERE peril_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReconciliationByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReconciliation
	for rows.Next() {
		var r EmeaHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.Quantity, &r.ReserveAmount, &r.ExpiryDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullReconciliationByExpiryDate2 returns every emea hull reconciliation matching the expiry date.
func (s *Store) FindEmeaHullReconciliationByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]EmeaHullReconciliation, error) {
	const q = `SELECT reconciliation_no, hull_ref, quantity, reserve_amount, expiry_date, remarks
		FROM qnm.emea_hull_reconciliation WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullReconciliationByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullReconciliation
	for rows.Next() {
		var r EmeaHullReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.HullRef, &r.Quantity, &r.ReserveAmount, &r.ExpiryDate, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

