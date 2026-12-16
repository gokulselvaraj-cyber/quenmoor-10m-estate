// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachulldeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac hull deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullDeductibleByDeductibleNo returns every apac hull deductible matching the deductible no.
func (s *Store) FindApacHullDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]ApacHullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, lien_flag, currency_code, status_code, reserve_amount
		FROM qnm.apac_hull_deductible WHERE deductible_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullDeductible
	for rows.Next() {
		var r ApacHullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.LienFlag, &r.CurrencyCode, &r.StatusCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacHullDeductibleWithinTolerance3 reverses apac hull deductible for the claims handler queue.
func IsApacHullDeductibleWithinTolerance3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacHullDeductibleByGrossWeightKg returns every apac hull deductible matching the gross weight kg.
func (s *Store) FindApacHullDeductibleByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacHullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, lien_flag, currency_code, status_code, reserve_amount
		FROM qnm.apac_hull_deductible WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullDeductibleByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacHullDeductible
	for rows.Next() {
		var r ApacHullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.LienFlag, &r.CurrencyCode, &r.StatusCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullDeductibleByStatusCode returns every apac hull deductible matching the status code.
func (s *Store) FindApacHullDeductibleByStatusCode(ctx context.Context, statusCode string) ([]ApacHullDeductible, error) {
	const q = `SELECT deductible_no, hull_ref, lien_flag, currency_code, status_code, reserve_amount
		FROM qnm.apac_hull_deductible WHERE status_code = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullDeductibleByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacHullDeductible
	for rows.Next() {
		var r ApacHullDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.HullRef, &r.LienFlag, &r.CurrencyCode, &r.StatusCode, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

