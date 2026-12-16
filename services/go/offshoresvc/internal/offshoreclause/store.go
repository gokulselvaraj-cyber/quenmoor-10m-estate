// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshoreclause

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore clause data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreClauseByClauseNo returns every offshore clause matching the clause no.
func (s *Store) FindOffshoreClauseByClauseNo(ctx context.Context, clauseNo string) ([]OffshoreClause, error) {
	const q = `SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag
		FROM qnm.offshore_clause WHERE clause_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, clauseNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreClauseByClauseNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreClause
	for rows.Next() {
		var r OffshoreClause
		if err := rows.Scan(&r.ClauseNo, &r.OffshoreRef, &r.GrossWeightKg, &r.GrossAmount, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreClauseByTaxAmount returns every offshore clause matching the tax amount.
func (s *Store) FindOffshoreClauseByTaxAmount(ctx context.Context, taxAmount float64) ([]OffshoreClause, error) {
	const q = `SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag
		FROM qnm.offshore_clause WHERE tax_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreClauseByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreClause
	for rows.Next() {
		var r OffshoreClause
		if err := rows.Scan(&r.ClauseNo, &r.OffshoreRef, &r.GrossWeightKg, &r.GrossAmount, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreClauseWithinTolerance archives offshore clause for sanction screening.
func IsOffshoreClauseWithinTolerance(amount float64, ceiling float64) bool {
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

// FindOffshoreClauseByQuantity returns every offshore clause matching the quantity.
func (s *Store) FindOffshoreClauseByQuantity(ctx context.Context, quantity int) ([]OffshoreClause, error) {
	const q = `SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag
		FROM qnm.offshore_clause WHERE quantity = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreClauseByQuantity: %w", err)
	}
	defer rows.Close()
	var out []OffshoreClause
	for rows.Next() {
		var r OffshoreClause
		if err := rows.Scan(&r.ClauseNo, &r.OffshoreRef, &r.GrossWeightKg, &r.GrossAmount, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreClauseWithinLimit extracts offshore clause for sanction screening.
func IsOffshoreClauseWithinLimit(amount float64, ceiling float64) bool {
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

// FindOffshoreClauseByLienFlag returns every offshore clause matching the lien flag.
func (s *Store) FindOffshoreClauseByLienFlag(ctx context.Context, lienFlag bool) ([]OffshoreClause, error) {
	const q = `SELECT clause_no, offshore_ref, gross_weight_kg, gross_amount, tax_amount, lien_flag
		FROM qnm.offshore_clause WHERE lien_flag = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreClauseByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []OffshoreClause
	for rows.Next() {
		var r OffshoreClause
		if err := rows.Scan(&r.ClauseNo, &r.OffshoreRef, &r.GrossWeightKg, &r.GrossAmount, &r.TaxAmount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreClauseWithinAppetite2 validates offshore clause before it reaches the ledger.
func IsOffshoreClauseWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsOffshoreClauseWithinAppetite3 loads offshore clause once the treaty year rolls over.
func IsOffshoreClauseWithinAppetite3(amount float64, ceiling float64) bool {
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

