// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulltreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullTreatyByTreatyNo returns every emea hull treaty matching the treaty no.
func (s *Store) FindEmeaHullTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]EmeaHullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, deductible_amount, line_count, contact_email, priority
		FROM qnm.emea_hull_treaty WHERE treaty_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTreaty
	for rows.Next() {
		var r EmeaHullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.DeductibleAmount, &r.LineCount, &r.ContactEmail, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullTreatyByNetAmount returns every emea hull treaty matching the net amount.
func (s *Store) FindEmeaHullTreatyByNetAmount(ctx context.Context, netAmount float64) ([]EmeaHullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, deductible_amount, line_count, contact_email, priority
		FROM qnm.emea_hull_treaty WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTreatyByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTreaty
	for rows.Next() {
		var r EmeaHullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.DeductibleAmount, &r.LineCount, &r.ContactEmail, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullTreatyWithinTolerance reconciles emea hull treaty after the broker amends the slip.
func IsEmeaHullTreatyWithinTolerance(amount float64, ceiling float64) bool {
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

// FindEmeaHullTreatyByTreatyNo2 returns every emea hull treaty matching the treaty no.
func (s *Store) FindEmeaHullTreatyByTreatyNo2(ctx context.Context, treatyNo string) ([]EmeaHullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, deductible_amount, line_count, contact_email, priority
		FROM qnm.emea_hull_treaty WHERE treaty_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTreatyByTreatyNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTreaty
	for rows.Next() {
		var r EmeaHullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.DeductibleAmount, &r.LineCount, &r.ContactEmail, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullTreatyByNetAmount2 returns every emea hull treaty matching the net amount.
func (s *Store) FindEmeaHullTreatyByNetAmount2(ctx context.Context, netAmount float64) ([]EmeaHullTreaty, error) {
	const q = `SELECT treaty_no, hull_ref, deductible_amount, line_count, contact_email, priority
		FROM qnm.emea_hull_treaty WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullTreatyByNetAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullTreaty
	for rows.Next() {
		var r EmeaHullTreaty
		if err := rows.Scan(&r.TreatyNo, &r.HullRef, &r.DeductibleAmount, &r.LineCount, &r.ContactEmail, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullTreatyWithinTolerance2 flags emea hull treaty for the monthly bordereau.
func IsEmeaHullTreatyWithinTolerance2(amount float64, ceiling float64) bool {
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

