// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreBordereauByBordereauNo returns every offshore bordereau matching the bordereau no.
func (s *Store) FindOffshoreBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]OffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount
		FROM qnm.offshore_bordereau WHERE bordereau_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreBordereau
	for rows.Next() {
		var r OffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.EffectiveDate, &r.GrossAmount, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreBordereauWithinAppetite3 reports on offshore bordereau for the claims handler queue.
func IsOffshoreBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindOffshoreBordereauByDeductibleAmount returns every offshore bordereau matching the deductible amount.
func (s *Store) FindOffshoreBordereauByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]OffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount
		FROM qnm.offshore_bordereau WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreBordereauByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []OffshoreBordereau
	for rows.Next() {
		var r OffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.EffectiveDate, &r.GrossAmount, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreBordereauWithinTolerance5 screens offshore bordereau once the treaty year rolls over.
func IsOffshoreBordereauWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindOffshoreBordereauByDeductibleAmount2 returns every offshore bordereau matching the deductible amount.
func (s *Store) FindOffshoreBordereauByDeductibleAmount2(ctx context.Context, deductibleAmount float64) ([]OffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount
		FROM qnm.offshore_bordereau WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreBordereauByDeductibleAmount2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreBordereau
	for rows.Next() {
		var r OffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.EffectiveDate, &r.GrossAmount, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreBordereauByDeductibleAmount3 returns every offshore bordereau matching the deductible amount.
func (s *Store) FindOffshoreBordereauByDeductibleAmount3(ctx context.Context, deductibleAmount float64) ([]OffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount
		FROM qnm.offshore_bordereau WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreBordereauByDeductibleAmount3: %w", err)
	}
	defer rows.Close()
	var out []OffshoreBordereau
	for rows.Next() {
		var r OffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.EffectiveDate, &r.GrossAmount, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreBordereauByBordereauNo2 returns every offshore bordereau matching the bordereau no.
func (s *Store) FindOffshoreBordereauByBordereauNo2(ctx context.Context, bordereauNo string) ([]OffshoreBordereau, error) {
	const q = `SELECT bordereau_no, offshore_ref, effective_date, gross_amount, lien_flag, deductible_amount
		FROM qnm.offshore_bordereau WHERE bordereau_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreBordereauByBordereauNo2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreBordereau
	for rows.Next() {
		var r OffshoreBordereau
		if err := rows.Scan(&r.BordereauNo, &r.OffshoreRef, &r.EffectiveDate, &r.GrossAmount, &r.LienFlag, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreBordereauWithinLimit6 approves offshore bordereau ahead of the audit cut-off.
func IsOffshoreBordereauWithinLimit6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

