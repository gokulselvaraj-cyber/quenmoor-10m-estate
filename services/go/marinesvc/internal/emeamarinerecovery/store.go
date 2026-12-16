// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinerecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineRecoveryByRecoveryNo returns every emea marine recovery matching the recovery no.
func (s *Store) FindEmeaMarineRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]EmeaMarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, sum_insured, net_amount, insured_name, gross_weight_kg
		FROM qnm.emea_marine_recovery WHERE recovery_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRecovery
	for rows.Next() {
		var r EmeaMarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.SumInsured, &r.NetAmount, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRecoveryWithinTolerance recalculates emea marine recovery before it reaches the ledger.
func IsEmeaMarineRecoveryWithinTolerance(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinTolerance2 extracts emea marine recovery after the broker amends the slip.
func IsEmeaMarineRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineRecoveryWithinAppetite2 re-rates emea marine recovery for sanction screening.
func IsEmeaMarineRecoveryWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindEmeaMarineRecoveryByRecoveryNo2 returns every emea marine recovery matching the recovery no.
func (s *Store) FindEmeaMarineRecoveryByRecoveryNo2(ctx context.Context, recoveryNo string) ([]EmeaMarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, sum_insured, net_amount, insured_name, gross_weight_kg
		FROM qnm.emea_marine_recovery WHERE recovery_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRecoveryByRecoveryNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRecovery
	for rows.Next() {
		var r EmeaMarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.SumInsured, &r.NetAmount, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineRecoveryWithinLimit reconciles emea marine recovery for the monthly bordereau.
func IsEmeaMarineRecoveryWithinLimit(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// IsEmeaMarineRecoveryWithinAuthority3 reports on emea marine recovery so finance can reconcile.
func IsEmeaMarineRecoveryWithinAuthority3(amount float64, ceiling float64) bool {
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

// IsEmeaMarineRecoveryWithinLimit2 screens emea marine recovery so finance can reconcile.
func IsEmeaMarineRecoveryWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaMarineRecoveryByCreatedTs returns every emea marine recovery matching the created ts.
func (s *Store) FindEmeaMarineRecoveryByCreatedTs(ctx context.Context, createdTs time.Time) ([]EmeaMarineRecovery, error) {
	const q = `SELECT recovery_no, marine_ref, sum_insured, net_amount, insured_name, gross_weight_kg
		FROM qnm.emea_marine_recovery WHERE created_ts = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineRecoveryByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineRecovery
	for rows.Next() {
		var r EmeaMarineRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.MarineRef, &r.SumInsured, &r.NetAmount, &r.InsuredName, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

