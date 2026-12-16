// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the offshore service.

package offshorerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads offshore recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindOffshoreRecoveryByRecoveryNo returns every offshore recovery matching the recovery no.
func (s *Store) FindOffshoreRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]OffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code
		FROM qnm.offshore_recovery WHERE recovery_no = $1 ORDER BY offshore_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRecovery
	for rows.Next() {
		var r OffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.SettlementDate, &r.ContainerCount, &r.ApprovedFlag, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindOffshoreRecoveryByCargoClass returns every offshore recovery matching the cargo class.
func (s *Store) FindOffshoreRecoveryByCargoClass(ctx context.Context, cargoClass string) ([]OffshoreRecovery, error) {
	const q = `SELECT recovery_no, offshore_ref, settlement_date, container_count, approved_flag, peril_code
		FROM qnm.offshore_recovery WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindOffshoreRecoveryByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []OffshoreRecovery
	for rows.Next() {
		var r OffshoreRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.OffshoreRef, &r.SettlementDate, &r.ContainerCount, &r.ApprovedFlag, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsOffshoreRecoveryWithinLimit3 re-rates offshore recovery after the broker amends the slip.
func IsOffshoreRecoveryWithinLimit3(amount float64, ceiling float64) bool {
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

// IsOffshoreRecoveryWithinLimit4 enriches offshore recovery so finance can reconcile.
func IsOffshoreRecoveryWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsOffshoreRecoveryWithinAppetite2 archives offshore recovery after the broker amends the slip.
func IsOffshoreRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

