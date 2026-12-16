// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcancellation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull cancellation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullCancellationByCancellationNo returns every emea hull cancellation matching the cancellation no.
func (s *Store) FindEmeaHullCancellationByCancellationNo(ctx context.Context, cancellationNo string) ([]EmeaHullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, updated_ts, peril_code, status_code, gross_weight_kg
		FROM qnm.emea_hull_cancellation WHERE cancellation_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancellationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCancellationByCancellationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCancellation
	for rows.Next() {
		var r EmeaHullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.UpdatedTs, &r.PerilCode, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCancellationByUpdatedTs returns every emea hull cancellation matching the updated ts.
func (s *Store) FindEmeaHullCancellationByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaHullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, updated_ts, peril_code, status_code, gross_weight_kg
		FROM qnm.emea_hull_cancellation WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCancellationByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCancellation
	for rows.Next() {
		var r EmeaHullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.UpdatedTs, &r.PerilCode, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCancellationByCargoClass returns every emea hull cancellation matching the cargo class.
func (s *Store) FindEmeaHullCancellationByCargoClass(ctx context.Context, cargoClass string) ([]EmeaHullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, updated_ts, peril_code, status_code, gross_weight_kg
		FROM qnm.emea_hull_cancellation WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCancellationByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCancellation
	for rows.Next() {
		var r EmeaHullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.UpdatedTs, &r.PerilCode, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCancellationByRatePct returns every emea hull cancellation matching the rate pct.
func (s *Store) FindEmeaHullCancellationByRatePct(ctx context.Context, ratePct float64) ([]EmeaHullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, updated_ts, peril_code, status_code, gross_weight_kg
		FROM qnm.emea_hull_cancellation WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCancellationByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCancellation
	for rows.Next() {
		var r EmeaHullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.UpdatedTs, &r.PerilCode, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullCancellationWithinLimit2 enriches emea hull cancellation ahead of the audit cut-off.
func IsEmeaHullCancellationWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaHullCancellationByGrossWeightKg returns every emea hull cancellation matching the gross weight kg.
func (s *Store) FindEmeaHullCancellationByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]EmeaHullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, updated_ts, peril_code, status_code, gross_weight_kg
		FROM qnm.emea_hull_cancellation WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCancellationByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCancellation
	for rows.Next() {
		var r EmeaHullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.UpdatedTs, &r.PerilCode, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullCancellationByCountryCode returns every emea hull cancellation matching the country code.
func (s *Store) FindEmeaHullCancellationByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullCancellation, error) {
	const q = `SELECT cancellation_no, hull_ref, updated_ts, peril_code, status_code, gross_weight_kg
		FROM qnm.emea_hull_cancellation WHERE country_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullCancellationByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCancellation
	for rows.Next() {
		var r EmeaHullCancellation
		if err := rows.Scan(&r.CancellationNo, &r.HullRef, &r.UpdatedTs, &r.PerilCode, &r.StatusCode, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

