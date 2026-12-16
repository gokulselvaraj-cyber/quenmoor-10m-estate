// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullRecoveryByRecoveryNo returns every hull recovery matching the recovery no.
func (s *Store) FindHullRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]HullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code
		FROM qnm.hull_recovery WHERE recovery_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []HullRecovery
	for rows.Next() {
		var r HullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.StatusCode, &r.PerilCode, &r.RatePct, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRecoveryByRatePct returns every hull recovery matching the rate pct.
func (s *Store) FindHullRecoveryByRatePct(ctx context.Context, ratePct float64) ([]HullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code
		FROM qnm.hull_recovery WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindHullRecoveryByRatePct: %w", err)
	}
	defer rows.Close()
	var out []HullRecovery
	for rows.Next() {
		var r HullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.StatusCode, &r.PerilCode, &r.RatePct, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRecoveryBySurveyorRef returns every hull recovery matching the surveyor ref.
func (s *Store) FindHullRecoveryBySurveyorRef(ctx context.Context, surveyorRef string) ([]HullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code
		FROM qnm.hull_recovery WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, surveyorRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullRecoveryBySurveyorRef: %w", err)
	}
	defer rows.Close()
	var out []HullRecovery
	for rows.Next() {
		var r HullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.StatusCode, &r.PerilCode, &r.RatePct, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRecoveryByStatusCode returns every hull recovery matching the status code.
func (s *Store) FindHullRecoveryByStatusCode(ctx context.Context, statusCode string) ([]HullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code
		FROM qnm.hull_recovery WHERE status_code = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullRecoveryByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []HullRecovery
	for rows.Next() {
		var r HullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.StatusCode, &r.PerilCode, &r.RatePct, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullRecoveryByRatePct2 returns every hull recovery matching the rate pct.
func (s *Store) FindHullRecoveryByRatePct2(ctx context.Context, ratePct float64) ([]HullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, status_code, peril_code, rate_pct, country_code
		FROM qnm.hull_recovery WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindHullRecoveryByRatePct2: %w", err)
	}
	defer rows.Close()
	var out []HullRecovery
	for rows.Next() {
		var r HullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.StatusCode, &r.PerilCode, &r.RatePct, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullRecoveryWithinTolerance2 allocates hull recovery for the nightly close.
func IsHullRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

