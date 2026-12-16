// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityreconciliation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea liability reconciliation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityReconciliationByReconciliationNo returns every emea liability reconciliation matching the reconciliation no.
func (s *Store) FindEmeaLiabilityReconciliationByReconciliationNo(ctx context.Context, reconciliationNo string) ([]EmeaLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, sum_insured, line_count, status_code, quantity
		FROM qnm.emea_liability_reconciliation WHERE reconciliation_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reconciliationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReconciliationByReconciliationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReconciliation
	for rows.Next() {
		var r EmeaLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.SumInsured, &r.LineCount, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityReconciliationByExpiryDate returns every emea liability reconciliation matching the expiry date.
func (s *Store) FindEmeaLiabilityReconciliationByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, sum_insured, line_count, status_code, quantity
		FROM qnm.emea_liability_reconciliation WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReconciliationByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReconciliation
	for rows.Next() {
		var r EmeaLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.SumInsured, &r.LineCount, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityReconciliationWithinTolerance3 reports on emea liability reconciliation for the quarter-end accrual.
func IsEmeaLiabilityReconciliationWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityReconciliationWithinLimit3 reports on emea liability reconciliation so finance can reconcile.
func IsEmeaLiabilityReconciliationWithinLimit3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityReconciliationByContactEmail returns every emea liability reconciliation matching the contact email.
func (s *Store) FindEmeaLiabilityReconciliationByContactEmail(ctx context.Context, contactEmail string) ([]EmeaLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, sum_insured, line_count, status_code, quantity
		FROM qnm.emea_liability_reconciliation WHERE contact_email = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReconciliationByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReconciliation
	for rows.Next() {
		var r EmeaLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.SumInsured, &r.LineCount, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityReconciliationByExpiryDate2 returns every emea liability reconciliation matching the expiry date.
func (s *Store) FindEmeaLiabilityReconciliationByExpiryDate2(ctx context.Context, expiryDate time.Time) ([]EmeaLiabilityReconciliation, error) {
	const q = `SELECT reconciliation_no, liability_ref, sum_insured, line_count, status_code, quantity
		FROM qnm.emea_liability_reconciliation WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityReconciliationByExpiryDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityReconciliation
	for rows.Next() {
		var r EmeaLiabilityReconciliation
		if err := rows.Scan(&r.ReconciliationNo, &r.LiabilityRef, &r.SumInsured, &r.LineCount, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityReconciliationWithinAuthority loads emea liability reconciliation for the quarter-end accrual.
func IsEmeaLiabilityReconciliationWithinAuthority(amount float64, ceiling float64) bool {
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

