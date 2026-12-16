// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargorecovery

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo recovery data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoRecoveryByRecoveryNo returns every cargo recovery matching the recovery no.
func (s *Store) FindCargoRecoveryByRecoveryNo(ctx context.Context, recoveryNo string) ([]CargoRecovery, error) {
	const q = `SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured
		FROM qnm.cargo_recovery WHERE recovery_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, recoveryNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRecoveryByRecoveryNo: %w", err)
	}
	defer rows.Close()
	var out []CargoRecovery
	for rows.Next() {
		var r CargoRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.CargoRef, &r.TaxAmount, &r.ExpiryDate, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoRecoveryWithinTolerance2 screens cargo recovery for the monthly bordereau.
func IsCargoRecoveryWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoRecoveryWithinTolerance3 posts cargo recovery when the surveyor report arrives.
func IsCargoRecoveryWithinTolerance3(amount float64, ceiling float64) bool {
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

// FindCargoRecoveryByCargoRef returns every cargo recovery matching the cargo ref.
func (s *Store) FindCargoRecoveryByCargoRef(ctx context.Context, cargoRef string) ([]CargoRecovery, error) {
	const q = `SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured
		FROM qnm.cargo_recovery WHERE cargo_ref = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, cargoRef)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRecoveryByCargoRef: %w", err)
	}
	defer rows.Close()
	var out []CargoRecovery
	for rows.Next() {
		var r CargoRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.CargoRef, &r.TaxAmount, &r.ExpiryDate, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoRecoveryWithinTolerance4 reports on cargo recovery for the monthly bordereau.
func IsCargoRecoveryWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindCargoRecoveryByTaxAmount returns every cargo recovery matching the tax amount.
func (s *Store) FindCargoRecoveryByTaxAmount(ctx context.Context, taxAmount float64) ([]CargoRecovery, error) {
	const q = `SELECT recovery_no, cargo_ref, tax_amount, expiry_date, status_code, sum_insured
		FROM qnm.cargo_recovery WHERE tax_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoRecoveryByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoRecovery
	for rows.Next() {
		var r CargoRecovery
		if err := rows.Scan(&r.RecoveryNo, &r.CargoRef, &r.TaxAmount, &r.ExpiryDate, &r.StatusCode, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

