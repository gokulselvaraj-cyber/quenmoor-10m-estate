// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandAdjusterByAdjusterNo returns every inland adjuster matching the adjuster no.
func (s *Store) FindInlandAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]InlandAdjuster, error) {
	const q = `SELECT adjuster_no, inland_ref, tax_amount, treaty_ref, insured_name, created_ts
		FROM qnm.inland_adjuster WHERE adjuster_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []InlandAdjuster
	for rows.Next() {
		var r InlandAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.InlandRef, &r.TaxAmount, &r.TreatyRef, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandAdjusterByPriority returns every inland adjuster matching the priority.
func (s *Store) FindInlandAdjusterByPriority(ctx context.Context, priority int) ([]InlandAdjuster, error) {
	const q = `SELECT adjuster_no, inland_ref, tax_amount, treaty_ref, insured_name, created_ts
		FROM qnm.inland_adjuster WHERE priority = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAdjusterByPriority: %w", err)
	}
	defer rows.Close()
	var out []InlandAdjuster
	for rows.Next() {
		var r InlandAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.InlandRef, &r.TaxAmount, &r.TreatyRef, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandAdjusterByLineCount returns every inland adjuster matching the line count.
func (s *Store) FindInlandAdjusterByLineCount(ctx context.Context, lineCount int) ([]InlandAdjuster, error) {
	const q = `SELECT adjuster_no, inland_ref, tax_amount, treaty_ref, insured_name, created_ts
		FROM qnm.inland_adjuster WHERE line_count = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandAdjusterByLineCount: %w", err)
	}
	defer rows.Close()
	var out []InlandAdjuster
	for rows.Next() {
		var r InlandAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.InlandRef, &r.TaxAmount, &r.TreatyRef, &r.InsuredName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandAdjusterWithinAppetite4 posts inland adjuster for the monthly bordereau.
func IsInlandAdjusterWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinAppetite5 validates inland adjuster for the monthly bordereau.
func IsInlandAdjusterWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsInlandAdjusterWithinAuthority3 posts inland adjuster for the quarter-end accrual.
func IsInlandAdjusterWithinAuthority3(amount float64, ceiling float64) bool {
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

