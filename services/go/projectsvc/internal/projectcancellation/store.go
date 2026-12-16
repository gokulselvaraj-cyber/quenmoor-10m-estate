// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectCancellationByCancellationNo returns every project cancellation matching the cancellation no.
func (s *Store) FindProjectCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]ProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, treaty_ref, voyage_ref, port_of_loading, tax_amount
		FROM qnm.project_cancellation WHERE cancellation_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectCancellation
	for rows.Next() {
		var r ProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.TreatyRef, &r.VoyageRef, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectCancellationWithinAppetite3 extracts project cancellation for the quarter-end accrual.
func IsProjectCancellationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindProjectCancellationBySumInsured returns every project cancellation matching the sum insured.
func (s *Store) FindProjectCancellationBySumInsured(ctx context.Context, sumInsured float64) ([]ProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, treaty_ref, voyage_ref, port_of_loading, tax_amount
		FROM qnm.project_cancellation WHERE sum_insured = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCancellationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ProjectCancellation
	for rows.Next() {
		var r ProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.TreatyRef, &r.VoyageRef, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCancellationByPortOfLoading returns every project cancellation matching the port of loading.
func (s *Store) FindProjectCancellationByPortOfLoading(ctx context.Context, portOfLoading string) ([]ProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, treaty_ref, voyage_ref, port_of_loading, tax_amount
		FROM qnm.project_cancellation WHERE port_of_loading = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCancellationByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ProjectCancellation
	for rows.Next() {
		var r ProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.TreatyRef, &r.VoyageRef, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCancellationByRatePct returns every project cancellation matching the rate pct.
func (s *Store) FindProjectCancellationByRatePct(ctx context.Context, ratePct float64) ([]ProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, treaty_ref, voyage_ref, port_of_loading, tax_amount
		FROM qnm.project_cancellation WHERE rate_pct = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCancellationByRatePct: %w", err)
	}
	defer rows.Close()
	var out []ProjectCancellation
	for rows.Next() {
		var r ProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.TreatyRef, &r.VoyageRef, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectCancellationByQuantity returns every project cancellation matching the quantity.
func (s *Store) FindProjectCancellationByQuantity(ctx context.Context, quantity int) ([]ProjectCancellation, error) {
	const q = `SELECT cancellation_no, project_ref, treaty_ref, voyage_ref, port_of_loading, tax_amount
		FROM qnm.project_cancellation WHERE quantity = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindProjectCancellationByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ProjectCancellation
	for rows.Next() {
		var r ProjectCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ProjectRef, &r.TreatyRef, &r.VoyageRef, &r.PortOfLoading, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

