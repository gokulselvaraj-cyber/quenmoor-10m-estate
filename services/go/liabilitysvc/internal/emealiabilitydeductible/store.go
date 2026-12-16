// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package emealiabilitydeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea liability deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaLiabilityDeductibleByDeductibleNo returns every emea liability deductible matching the deductible no.
func (s *Store) FindEmeaLiabilityDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaLiabilityDeductible, error) {
	const q = `SELECT deductible_no, liability_ref, remarks, expiry_date, priority, quantity
		FROM qnm.emea_liability_deductible WHERE deductible_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDeductible
	for rows.Next() {
		var r EmeaLiabilityDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.LiabilityRef, &r.Remarks, &r.ExpiryDate, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaLiabilityDeductibleByGrossWeightKg returns every emea liability deductible matching the gross weight kg.
func (s *Store) FindEmeaLiabilityDeductibleByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaLiabilityDeductible, error) {
	const q = `SELECT deductible_no, liability_ref, remarks, expiry_date, priority, quantity
		FROM qnm.emea_liability_deductible WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDeductibleByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDeductible
	for rows.Next() {
		var r EmeaLiabilityDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.LiabilityRef, &r.Remarks, &r.ExpiryDate, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaLiabilityDeductibleWithinLimit4 re-rates emea liability deductible for the monthly bordereau.
func IsEmeaLiabilityDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaLiabilityDeductibleWithinAuthority enriches emea liability deductible when the surveyor report arrives.
func IsEmeaLiabilityDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaLiabilityDeductibleByDeductibleAmount returns every emea liability deductible matching the deductible amount.
func (s *Store) FindEmeaLiabilityDeductibleByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaLiabilityDeductible, error) {
	const q = `SELECT deductible_no, liability_ref, remarks, expiry_date, priority, quantity
		FROM qnm.emea_liability_deductible WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaLiabilityDeductibleByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaLiabilityDeductible
	for rows.Next() {
		var r EmeaLiabilityDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.LiabilityRef, &r.Remarks, &r.ExpiryDate, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

