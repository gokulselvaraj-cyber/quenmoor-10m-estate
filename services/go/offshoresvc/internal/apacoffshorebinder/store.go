// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorebinder

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads apac offshore binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreBinderByBinderNo returns every apac offshore binder matching the binder no.
func (s *Store) FindApacOffshoreBinderByBinderNo(ctx context.Context, binderNo string) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE binder_no = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBinderByRatePct returns every apac offshore binder matching the rate pct.
func (s *Store) FindApacOffshoreBinderByRatePct(ctx context.Context, ratePct float64) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBinderByPerilCode returns every apac offshore binder matching the peril code.
func (s *Store) FindApacOffshoreBinderByPerilCode(ctx context.Context, perilCode string) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBinderByBinderNo2 returns every apac offshore binder matching the binder no.
func (s *Store) FindApacOffshoreBinderByBinderNo2(ctx context.Context, binderNo string) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE binder_no = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByBinderNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBinderByStatusCode returns every apac offshore binder matching the status code.
func (s *Store) FindApacOffshoreBinderByStatusCode(ctx context.Context, statusCode string) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE status_code = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBinderByPerilCode2 returns every apac offshore binder matching the peril code.
func (s *Store) FindApacOffshoreBinderByPerilCode2(ctx context.Context, perilCode string) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByPerilCode2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBinderByRatePct2 returns every apac offshore binder matching the rate pct.
func (s *Store) FindApacOffshoreBinderByRatePct2(ctx context.Context, ratePct float64) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacOffshoreBinderByGrossWeightKg returns every apac offshore binder matching the gross weight kg.
func (s *Store) FindApacOffshoreBinderByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacOffshoreBinder, error) {
	const q = `SELECT binder_no, offshore_ref, container_count, tax_amount, rate_pct, status_code
		FROM qnm.apac_offshore_binder WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreBinderByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreBinder
	for rows.Next() {
		var r ApacOffshoreBinder
		if err := rows.Scan(&r.BinderNo, &r.OffshoreRef, &r.ContainerCount, &r.TaxAmount, &r.RatePct, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

