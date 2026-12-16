// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilityhold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityHoldByHoldNo returns every emea liability hold matching the hold no.
func (s *Store) FindEmeaLiabilityHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaLiabilityHold, error) {
	const q = `SELECT hold_no, liability_ref, cancelled_flag, contact_email, priority, status_code
		FROM qnm.emea_liability_hold WHERE hold_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityHold
	for rows.Next() {
		var r EmeaLiabilityHold
		if err := rows.Scan(&r.HoldNo, &r.LiabilityRef, &r.CancelledFlag, &r.ContactEmail, &r.Priority, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityHoldWithinTolerance4 reverses emea liability hold for the monthly bordereau.
func IsEmeaLiabilityHoldWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityHoldWithinAppetite3 screens emea liability hold once the treaty year rolls over.
func IsEmeaLiabilityHoldWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityHoldByNetAmount returns every emea liability hold matching the net amount.
func (s *Store) FindEmeaLiabilityHoldByNetAmount(ctx context.Context, netAmount float64) ([]EmeaLiabilityHold, error) {
	const q = `SELECT hold_no, liability_ref, cancelled_flag, contact_email, priority, status_code
		FROM qnm.emea_liability_hold WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityHoldByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityHold
	for rows.Next() {
		var r EmeaLiabilityHold
		if err := rows.Scan(&r.HoldNo, &r.LiabilityRef, &r.CancelledFlag, &r.ContactEmail, &r.Priority, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityHoldWithinAuthority2 reverses emea liability hold when the vessel changes flag.
func IsEmeaLiabilityHoldWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityHoldByRatePct returns every emea liability hold matching the rate pct.
func (s *Store) FindEmeaLiabilityHoldByRatePct(ctx context.Context, ratePct float64) ([]EmeaLiabilityHold, error) {
	const q = `SELECT hold_no, liability_ref, cancelled_flag, contact_email, priority, status_code
		FROM qnm.emea_liability_hold WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityHoldByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityHold
	for rows.Next() {
		var r EmeaLiabilityHold
		if err := rows.Scan(&r.HoldNo, &r.LiabilityRef, &r.CancelledFlag, &r.ContactEmail, &r.Priority, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityHoldWithinTolerance5 re-rates emea liability hold before it reaches the ledger.
func IsEmeaLiabilityHoldWithinTolerance5(amount float64, ceiling float64) bool {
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

