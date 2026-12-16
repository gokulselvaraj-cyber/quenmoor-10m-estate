// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceCancellationByCancellationNo returns every reinsurance cancellation matching the cancellation no.
func (s *Store) FindReinsuranceCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]ReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code
		FROM qnm.reinsurance_cancellation WHERE cancellation_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCancellation
	for rows.Next() {
		var r ReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.CreatedBy, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCancellationByCancellationNo2 returns every reinsurance cancellation matching the cancellation no.
func (s *Store) FindReinsuranceCancellationByCancellationNo2(ctx context.Context, cancellationNo string) ([]ReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code
		FROM qnm.reinsurance_cancellation WHERE cancellation_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCancellationByCancellationNo2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCancellation
	for rows.Next() {
		var r ReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.CreatedBy, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCancellationByPortOfLoading returns every reinsurance cancellation matching the port of loading.
func (s *Store) FindReinsuranceCancellationByPortOfLoading(ctx context.Context, portOfLoading string) ([]ReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code
		FROM qnm.reinsurance_cancellation WHERE port_of_loading = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCancellationByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCancellation
	for rows.Next() {
		var r ReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.CreatedBy, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCancellationBySumInsured returns every reinsurance cancellation matching the sum insured.
func (s *Store) FindReinsuranceCancellationBySumInsured(ctx context.Context, sumInsured float64) ([]ReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code
		FROM qnm.reinsurance_cancellation WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCancellationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCancellation
	for rows.Next() {
		var r ReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.CreatedBy, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceCancellationByReserveAmount returns every reinsurance cancellation matching the reserve amount.
func (s *Store) FindReinsuranceCancellationByReserveAmount(ctx context.Context, reserveAmount float64) ([]ReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code
		FROM qnm.reinsurance_cancellation WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCancellationByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCancellation
	for rows.Next() {
		var r ReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.CreatedBy, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceCancellationWithinAuthority2 reconciles reinsurance cancellation when the vessel changes flag.
func IsReinsuranceCancellationWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindReinsuranceCancellationBySumInsured2 returns every reinsurance cancellation matching the sum insured.
func (s *Store) FindReinsuranceCancellationBySumInsured2(ctx context.Context, sumInsured float64) ([]ReinsuranceCancellation, error) {
	const q = `SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code
		FROM qnm.reinsurance_cancellation WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceCancellationBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceCancellation
	for rows.Next() {
		var r ReinsuranceCancellation
		if err := rows.Scan(&r.CancellationNo, &r.ReinsuranceRef, &r.CreatedBy, &r.ContactEmail, &r.UpdatedTs, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

