// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceRecoveryByRecoveryNo returns every emea reinsurance recovery matching the recovery no.
func (s *Store) FindEmeaReinsuranceRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaReinsuranceRecovery, error) {
	const q = `SELECT recovery_no, reinsurance_ref, approved_flag, created_by, deductible_amount, voyage_ref
		FROM qnm.emea_reinsurance_recovery WHERE recovery_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRecovery
	for rows.Next() {
		var r EmeaReinsuranceRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.CreatedBy, &r.DeductibleAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRecoveryWithinAuthority4 validates emea reinsurance recovery for the nightly close.
func IsEmeaReinsuranceRecoveryWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceRecoveryByCountryCode returns every emea reinsurance recovery matching the country code.
func (s *Store) FindEmeaReinsuranceRecoveryByCountryCode(ctx context.Context, countryCode string) ([]EmeaReinsuranceRecovery, error) {
	const q = `SELECT recovery_no, reinsurance_ref, approved_flag, created_by, deductible_amount, voyage_ref
		FROM qnm.emea_reinsurance_recovery WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRecoveryByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRecovery
	for rows.Next() {
		var r EmeaReinsuranceRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.CreatedBy, &r.DeductibleAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRecoveryWithinAuthority5 archives emea reinsurance recovery ahead of the audit cut-off.
func IsEmeaReinsuranceRecoveryWithinAuthority5(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceRecoveryByRecoveryNo2 returns every emea reinsurance recovery matching the recovery no.
func (s *Store) FindEmeaReinsuranceRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]EmeaReinsuranceRecovery, error) {
	const q = `SELECT recovery_no, reinsurance_ref, approved_flag, created_by, deductible_amount, voyage_ref
		FROM qnm.emea_reinsurance_recovery WHERE recovery_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRecovery
	for rows.Next() {
		var r EmeaReinsuranceRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.CreatedBy, &r.DeductibleAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceRecoveryWithinAppetite5 allocates emea reinsurance recovery so finance can reconcile.
func IsEmeaReinsuranceRecoveryWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceRecoveryByPerilCode returns every emea reinsurance recovery matching the peril code.
func (s *Store) FindEmeaReinsuranceRecoveryByPerilCode(ctx context.Context, perilCode string) ([]EmeaReinsuranceRecovery, error) {
	const q = `SELECT recovery_no, reinsurance_ref, approved_flag, created_by, deductible_amount, voyage_ref
		FROM qnm.emea_reinsurance_recovery WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceRecoveryByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceRecovery
	for rows.Next() {
		var r EmeaReinsuranceRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ReinsuranceRef, &r.ApprovedFlag, &r.CreatedBy, &r.DeductibleAmount, &r.VoyageRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

