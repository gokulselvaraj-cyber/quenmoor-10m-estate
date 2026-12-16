// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package apachullbordereau

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac hull bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacHullBordereauByBordereauNo returns every apac hull bordereau matching the bordereau no.
func (s *Store) FindApacHullBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]ApacHullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, approved_flag, currency_code, sum_insured, deductible_amount
		FROM qnm.apac_hull_bordereau WHERE bordereau_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []ApacHullBordereau
	for rows.Next() {
		var r ApacHullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.ApprovedFlag, &r.CurrencyCode, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullBordereauBySumInsured returns every apac hull bordereau matching the sum insured.
func (s *Store) FindApacHullBordereauBySumInsured(ctx context.Context, sumInsured float64) ([]ApacHullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, approved_flag, currency_code, sum_insured, deductible_amount
		FROM qnm.apac_hull_bordereau WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullBordereauBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacHullBordereau
	for rows.Next() {
		var r ApacHullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.ApprovedFlag, &r.CurrencyCode, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullBordereauByGrossWeightKg returns every apac hull bordereau matching the gross weight kg.
func (s *Store) FindApacHullBordereauByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacHullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, approved_flag, currency_code, sum_insured, deductible_amount
		FROM qnm.apac_hull_bordereau WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullBordereauByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacHullBordereau
	for rows.Next() {
		var r ApacHullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.ApprovedFlag, &r.CurrencyCode, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacHullBordereauByCancelledFlag returns every apac hull bordereau matching the cancelled flag.
func (s *Store) FindApacHullBordereauByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ApacHullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, approved_flag, currency_code, sum_insured, deductible_amount
		FROM qnm.apac_hull_bordereau WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacHullBordereauByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacHullBordereau
	for rows.Next() {
		var r ApacHullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.ApprovedFlag, &r.CurrencyCode, &r.SumInsured, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

