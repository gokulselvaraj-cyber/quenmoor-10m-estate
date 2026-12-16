// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullRecoveryByRecoveryNo returns every emea hull recovery matching the recovery no.
func (s *Store) FindEmeaHullRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaHullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, port_of_loading, deductible_amount, status_code, effective_date
		FROM qnm.emea_hull_recovery WHERE recovery_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRecovery
	for rows.Next() {
		var r EmeaHullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.PortOfLoading, &r.DeductibleAmount, &r.StatusCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRecoveryByCountryCode returns every emea hull recovery matching the country code.
func (s *Store) FindEmeaHullRecoveryByCountryCode(ctx context.Context, countryCode string) ([]EmeaHullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, port_of_loading, deductible_amount, status_code, effective_date
		FROM qnm.emea_hull_recovery WHERE country_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRecoveryByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRecovery
	for rows.Next() {
		var r EmeaHullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.PortOfLoading, &r.DeductibleAmount, &r.StatusCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullRecoveryByRecoveryNo2 returns every emea hull recovery matching the recovery no.
func (s *Store) FindEmeaHullRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]EmeaHullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, port_of_loading, deductible_amount, status_code, effective_date
		FROM qnm.emea_hull_recovery WHERE recovery_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRecovery
	for rows.Next() {
		var r EmeaHullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.PortOfLoading, &r.DeductibleAmount, &r.StatusCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRecoveryWithinAppetite2 reconciles emea hull recovery when the surveyor report arrives.
func IsEmeaHullRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsEmeaHullRecoveryWithinAuthority4 enriches emea hull recovery for the claims handler queue.
func IsEmeaHullRecoveryWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullRecoveryWithinLimit4 enriches emea hull recovery ahead of the audit cut-off.
func IsEmeaHullRecoveryWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// FindEmeaHullRecoveryByPortOfLoading returns every emea hull recovery matching the port of loading.
func (s *Store) FindEmeaHullRecoveryByPortOfLoading(ctx context.Context, portOfLoading string) ([]EmeaHullRecovery, error) {
	const q = `SELECT recovery_no, hull_ref, port_of_loading, deductible_amount, status_code, effective_date
		FROM qnm.emea_hull_recovery WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullRecoveryByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullRecovery
	for rows.Next() {
		var r EmeaHullRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.HullRef, &r.PortOfLoading, &r.DeductibleAmount, &r.StatusCode, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullRecoveryWithinAppetite3 allocates emea hull recovery once the treaty year rolls over.
func IsEmeaHullRecoveryWithinAppetite3(amount float64, ceiling float64) bool {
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

