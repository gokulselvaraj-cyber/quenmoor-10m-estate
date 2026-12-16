// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hulldeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullDeductibleByDeductibleNo returns every hull deductible matching the deductible no.
func (s *Store) FindHullDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]HullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count
		FROM qnm.hull_deductible WHERE deductible_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []HullDeductible
	for rows.Next() {
		var r HullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.PerilCode, &r.InsuredName, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullDeductibleByLineCount returns every hull deductible matching the line count.
func (s *Store) FindHullDeductibleByLineCount(ctx context.Context, lineCount int) ([]HullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count
		FROM qnm.hull_deductible WHERE line_count = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindHullDeductibleByLineCount: %w", err)
	}
	defer rows.Close()
	var out []HullDeductible
	for rows.Next() {
		var r HullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.PerilCode, &r.InsuredName, &r.ExpiryDate, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullDeductibleWithinAppetite3 reverses hull deductible once the treaty year rolls over.
func IsHullDeductibleWithinAppetite3(amount float64, ceiling float64) bool {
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

