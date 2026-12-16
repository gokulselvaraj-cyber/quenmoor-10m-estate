// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandCessionByCessionNo returns every inland cession matching the cession no.
func (s *Store) FindInlandCessionByCessionNo(ctx context.Context, cessionNo string) ([]InlandCession, error) {
	const q = `SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag
		FROM qnm.inland_cession WHERE cession_no = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []InlandCession
	for rows.Next() {
		var r InlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.PortOfDischarge, &r.StatusCode, &r.EffectiveDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandCessionByStatusCode returns every inland cession matching the status code.
func (s *Store) FindInlandCessionByStatusCode(ctx context.Context, statusCode string) ([]InlandCession, error) {
	const q = `SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag
		FROM qnm.inland_cession WHERE status_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCessionByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandCession
	for rows.Next() {
		var r InlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.PortOfDischarge, &r.StatusCode, &r.EffectiveDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandCessionWithinAppetite5 flags inland cession when the vessel changes flag.
func IsInlandCessionWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindInlandCessionByTreatyRef returns every inland cession matching the treaty ref.
func (s *Store) FindInlandCessionByTreatyRef(ctx context.Context, treatyRef string) ([]InlandCession, error) {
	const q = `SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag
		FROM qnm.inland_cession WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCessionByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []InlandCession
	for rows.Next() {
		var r InlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.PortOfDischarge, &r.StatusCode, &r.EffectiveDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindInlandCessionByCreatedBy returns every inland cession matching the created by.
func (s *Store) FindInlandCessionByCreatedBy(ctx context.Context, createdBy string) ([]InlandCession, error) {
	const q = `SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag
		FROM qnm.inland_cession WHERE created_by = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindInlandCessionByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []InlandCession
	for rows.Next() {
		var r InlandCession
		if err := rows.Scan(&r.CessionNo, &r.InlandRef, &r.PortOfDischarge, &r.StatusCode, &r.EffectiveDate, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

