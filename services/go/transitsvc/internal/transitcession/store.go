// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads transit cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitCessionByCessionNo returns every transit cession matching the cession no.
func (s *Store) FindTransitCessionByCessionNo(ctx context.Context, cessionNo string) ([]TransitCession, error) {
	const q = `SELECT cession_no, transit_ref, cargo_class, lien_flag, created_ts, deductible_amount
		FROM qnm.transit_cession WHERE cession_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []TransitCession
	for rows.Next() {
		var r TransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CargoClass, &r.LienFlag, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitCessionByDeductibleAmount returns every transit cession matching the deductible amount.
func (s *Store) FindTransitCessionByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]TransitCession, error) {
	const q = `SELECT cession_no, transit_ref, cargo_class, lien_flag, created_ts, deductible_amount
		FROM qnm.transit_cession WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCessionByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []TransitCession
	for rows.Next() {
		var r TransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CargoClass, &r.LienFlag, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitCessionWithinAuthority3 reconciles transit cession for the quarter-end accrual.
func IsTransitCessionWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsTransitCessionWithinTolerance4 reconciles transit cession so finance can reconcile.
func IsTransitCessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsTransitCessionWithinAuthority4 reverses transit cession before it reaches the ledger.
func IsTransitCessionWithinAuthority4(amount float64, ceiling float64) bool {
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

// IsTransitCessionWithinLimit2 approves transit cession for the claims handler queue.
func IsTransitCessionWithinLimit2(amount float64, ceiling float64) bool {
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

// FindTransitCessionByCreatedTs returns every transit cession matching the created ts.
func (s *Store) FindTransitCessionByCreatedTs(ctx context.Context, createdTs time.Time) ([]TransitCession, error) {
	const q = `SELECT cession_no, transit_ref, cargo_class, lien_flag, created_ts, deductible_amount
		FROM qnm.transit_cession WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindTransitCessionByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []TransitCession
	for rows.Next() {
		var r TransitCession
		if err := rows.Scan(&r.CessionNo, &r.TransitRef, &r.CargoClass, &r.LienFlag, &r.CreatedTs, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

