// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package apacoffshorerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac offshore recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacOffshoreRecoveryByRecoveryNo returns every apac offshore recovery matching the recovery no.
func (s *Store) FindApacOffshoreRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]ApacOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, lien_flag, container_count, gross_weight_kg, settlement_date
		FROM qnm.apac_offshore_recovery WHERE recovery_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRecovery
	for rows.Next() {
		var r ApacOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.LienFlag, &r.ContainerCount, &r.GrossWeightKg, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreRecoveryWithinTolerance5 validates apac offshore recovery for the nightly close.
func IsApacOffshoreRecoveryWithinTolerance5(amount float64, ceiling float64) bool {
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

// FindApacOffshoreRecoveryByRecoveryNo2 returns every apac offshore recovery matching the recovery no.
func (s *Store) FindApacOffshoreRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]ApacOffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, lien_flag, container_count, gross_weight_kg, settlement_date
		FROM qnm.apac_offshore_recovery WHERE recovery_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacOffshoreRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacOffshoreRecovery
	for rows.Next() {
		var r ApacOffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.LienFlag, &r.ContainerCount, &r.GrossWeightKg, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacOffshoreRecoveryWithinAuthority extracts apac offshore recovery for the nightly close.
func IsApacOffshoreRecoveryWithinAuthority(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

