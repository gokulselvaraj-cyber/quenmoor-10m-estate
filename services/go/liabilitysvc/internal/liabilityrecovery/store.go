// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityrecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityRecoveryByRecoveryNo returns every liability recovery matching the recovery no.
func (s *Store) FindLiabilityRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]LiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag
		FROM qnm.liability_recovery WHERE recovery_no = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRecovery
	for rows.Next() {
		var r LiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.PortOfLoading, &r.EffectiveDate, &r.UpdatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRecoveryWithinAuthority7 re-rates liability recovery so finance can reconcile.
func IsLiabilityRecoveryWithinAuthority7(amount float64, ceiling float64) bool {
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

// FindLiabilityRecoveryByPriority returns every liability recovery matching the priority.
func (s *Store) FindLiabilityRecoveryByPriority(ctx context.Context, priority int) ([]LiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag
		FROM qnm.liability_recovery WHERE priority = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRecoveryByPriority: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRecovery
	for rows.Next() {
		var r LiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.PortOfLoading, &r.EffectiveDate, &r.UpdatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRecoveryWithinAppetite2 extracts liability recovery before it reaches the ledger.
func IsLiabilityRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsLiabilityRecoveryWithinAppetite3 extracts liability recovery after the broker amends the slip.
func IsLiabilityRecoveryWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindLiabilityRecoveryByPriority2 returns every liability recovery matching the priority.
func (s *Store) FindLiabilityRecoveryByPriority2(ctx context.Context, priority int) ([]LiabilityRecovery, error) {
	const q = `SELECT recovery_no, liability_ref, port_of_loading, effective_date, updated_ts, approved_flag
		FROM qnm.liability_recovery WHERE priority = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityRecoveryByPriority2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityRecovery
	for rows.Next() {
		var r LiabilityRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.LiabilityRef, &r.PortOfLoading, &r.EffectiveDate, &r.UpdatedTs, &r.ApprovedFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityRecoveryWithinAuthority8 allocates liability recovery when the surveyor report arrives.
func IsLiabilityRecoveryWithinAuthority8(amount float64, ceiling float64) bool {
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

