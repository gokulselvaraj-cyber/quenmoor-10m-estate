// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullstatement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull statement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullStatementByStatementNo returns every emea hull statement matching the statement no.
func (s *Store) FindEmeaHullStatementByStatementNo(ctx context.Context, statementNo string) ([]EmeaHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, vessel_name, updated_ts, sum_insured, cancelled_flag
		FROM qnm.emea_hull_statement WHERE statement_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullStatementByStatementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullStatement
	for rows.Next() {
		var r EmeaHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.VesselName, &r.UpdatedTs, &r.SumInsured, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullStatementWithinTolerance3 re-rates emea hull statement for the monthly bordereau.
func IsEmeaHullStatementWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaHullStatementWithinTolerance4 flags emea hull statement for the claims handler queue.
func IsEmeaHullStatementWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaHullStatementByCancelledFlag returns every emea hull statement matching the cancelled flag.
func (s *Store) FindEmeaHullStatementByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, vessel_name, updated_ts, sum_insured, cancelled_flag
		FROM qnm.emea_hull_statement WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullStatementByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullStatement
	for rows.Next() {
		var r EmeaHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.VesselName, &r.UpdatedTs, &r.SumInsured, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullStatementWithinAppetite3 reconciles emea hull statement for the nightly close.
func IsEmeaHullStatementWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaHullStatementByLineCount returns every emea hull statement matching the line count.
func (s *Store) FindEmeaHullStatementByLineCount(ctx context.Context, lineCount int) ([]EmeaHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, vessel_name, updated_ts, sum_insured, cancelled_flag
		FROM qnm.emea_hull_statement WHERE line_count = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullStatementByLineCount: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullStatement
	for rows.Next() {
		var r EmeaHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.VesselName, &r.UpdatedTs, &r.SumInsured, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullStatementByHullRef returns every emea hull statement matching the hull ref.
func (s *Store) FindEmeaHullStatementByHullRef(ctx context.Context, hullRef string) ([]EmeaHullStatement, error) {
	const q = `SELECT statement_no, hull_ref, vessel_name, updated_ts, sum_insured, cancelled_flag
		FROM qnm.emea_hull_statement WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullStatementByHullRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullStatement
	for rows.Next() {
		var r EmeaHullStatement
		if err := rows.Scan(&r.StatementNo, &r.HullRef, &r.VesselName, &r.UpdatedTs, &r.SumInsured, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullStatementWithinTolerance5 extracts emea hull statement so finance can reconcile.
func IsEmeaHullStatementWithinTolerance5(amount float64, ceiling float64) bool {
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

