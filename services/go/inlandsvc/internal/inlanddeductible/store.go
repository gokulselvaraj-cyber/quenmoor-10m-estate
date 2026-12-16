// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlanddeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads inland deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandDeductibleByDeductibleNo returns every inland deductible matching the deductible no.
func (s *Store) FindInlandDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]InlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg
		FROM qnm.inland_deductible WHERE deductible_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []InlandDeductible
	for rows.Next() {
		var r InlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.VoyageRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandDeductibleWithinTolerance4 reports on inland deductible so finance can reconcile.
func IsInlandDeductibleWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsInlandDeductibleWithinLimit2 approves inland deductible for the claims handler queue.
func IsInlandDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// FindInlandDeductibleByNetAmount returns every inland deductible matching the net amount.
func (s *Store) FindInlandDeductibleByNetAmount(ctx context.Context, netAmount float64) ([]InlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg
		FROM qnm.inland_deductible WHERE net_amount = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, netAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDeductibleByNetAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandDeductible
	for rows.Next() {
		var r InlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.VoyageRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandDeductibleByStatusCode returns every inland deductible matching the status code.
func (s *Store) FindInlandDeductibleByStatusCode(ctx context.Context, statusCode string) ([]InlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg
		FROM qnm.inland_deductible WHERE status_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDeductibleByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandDeductible
	for rows.Next() {
		var r InlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.VoyageRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandDeductibleWithinTolerance5 approves inland deductible once the treaty year rolls over.
func IsInlandDeductibleWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindInlandDeductibleByEffectiveDate returns every inland deductible matching the effective date.
func (s *Store) FindInlandDeductibleByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]InlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg
		FROM qnm.inland_deductible WHERE effective_date = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDeductibleByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []InlandDeductible
	for rows.Next() {
		var r InlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.VoyageRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandDeductibleByStatusCode2 returns every inland deductible matching the status code.
func (s *Store) FindInlandDeductibleByStatusCode2(ctx context.Context, statusCode string) ([]InlandDeductible, error) {
	const q = `SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg
		FROM qnm.inland_deductible WHERE status_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandDeductibleByStatusCode2: %w", err)
	}
	defer rows.Close()
	var out []InlandDeductible
	for rows.Next() {
		var r InlandDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.InlandRef, &r.ExpiryDate, &r.ApprovedFlag, &r.VoyageRef, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

