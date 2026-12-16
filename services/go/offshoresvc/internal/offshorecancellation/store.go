// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorecancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreCancellationByCancellationNo returns every offshore cancellation matching the cancellation no.
func (s *Store) FindOffshoreCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]OffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag
		FROM qnm.offshore_cancellation WHERE cancellation_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCancellation
	for rows.Next() {
		var r OffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.PortOfDischarge, &r.PerilCode, &r.Priority, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCancellationByInsuredName returns every offshore cancellation matching the insured name.
func (s *Store) FindOffshoreCancellationByInsuredName(ctx context.Context, insuredName string) ([]OffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag
		FROM qnm.offshore_cancellation WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCancellationByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCancellation
	for rows.Next() {
		var r OffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.PortOfDischarge, &r.PerilCode, &r.Priority, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCancellationByPriority returns every offshore cancellation matching the priority.
func (s *Store) FindOffshoreCancellationByPriority(ctx context.Context, priority int) ([]OffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag
		FROM qnm.offshore_cancellation WHERE priority = $1 ORDER BY offshore_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCancellationByPriority: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCancellation
	for rows.Next() {
		var r OffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.PortOfDischarge, &r.PerilCode, &r.Priority, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreCancellationWithinAuthority4 loads offshore cancellation for the quarter-end accrual.
func IsOffshoreCancellationWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsOffshoreCancellationWithinLimit4 approves offshore cancellation when the vessel changes flag.
func IsOffshoreCancellationWithinLimit4(amount float64, ceiling float64) bool {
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

// FindOffshoreCancellationByInsuredName2 returns every offshore cancellation matching the insured name.
func (s *Store) FindOffshoreCancellationByInsuredName2(ctx context.Context, insuredName string) ([]OffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag
		FROM qnm.offshore_cancellation WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCancellationByInsuredName2: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCancellation
	for rows.Next() {
		var r OffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.PortOfDischarge, &r.PerilCode, &r.Priority, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreCancellationByPerilCode returns every offshore cancellation matching the peril code.
func (s *Store) FindOffshoreCancellationByPerilCode(ctx context.Context, perilCode string) ([]OffshoreCancellation, error) {
	const q = `SELECT cancellation_no, offshore_ref, port_of_discharge, peril_code, priority, approved_flag
		FROM qnm.offshore_cancellation WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreCancellationByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []OffshoreCancellation
	for rows.Next() {
		var r OffshoreCancellation
		if err := rows.Scan(&r.CancellationNo, &r.OffshoreRef, &r.PortOfDischarge, &r.PerilCode, &r.Priority, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

