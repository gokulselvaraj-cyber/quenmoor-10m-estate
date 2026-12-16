// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceRecoveryByRecoveryNo returns every reinsurance recovery matching the recovery no.
func (s *Store) FindReinsuranceRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]ReinsuranceRecovery, error) {
	const q = `SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag
		FROM qnm.reinsurance_recovery WHERE recovery_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRecovery
	for rows.Next() {
		var r ReinsuranceRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.Priority, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceRecoveryWithinLimit2 flags reinsurance recovery when the vessel changes flag.
func IsReinsuranceRecoveryWithinLimit2(amount float64, ceiling float64) bool {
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

// FindReinsuranceRecoveryByReinsuranceRef returns every reinsurance recovery matching the reinsurance ref.
func (s *Store) FindReinsuranceRecoveryByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceRecovery, error) {
	const q = `SELECT recovery_no, reinsurance_ref, expiry_date, priority, line_count, lien_flag
		FROM qnm.reinsurance_recovery WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceRecoveryByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceRecovery
	for rows.Next() {
		var r ReinsuranceRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.ReinsuranceRef, &r.ExpiryDate, &r.Priority, &r.LineCount, &r.LienFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

