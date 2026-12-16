// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargodeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads cargo deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoDeductibleByDeductibleNo returns every cargo deductible matching the deductible no.
func (s *Store) FindCargoDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]CargoDeductible, error) {
	const q = `SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts
		FROM qnm.cargo_deductible WHERE deductible_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []CargoDeductible
	for rows.Next() {
		var r CargoDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.CargoRef, &r.EffectiveDate, &r.CreatedBy, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoDeductibleByCreatedBy returns every cargo deductible matching the created by.
func (s *Store) FindCargoDeductibleByCreatedBy(ctx context.Context, createdBy string) ([]CargoDeductible, error) {
	const q = `SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts
		FROM qnm.cargo_deductible WHERE created_by = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDeductibleByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []CargoDeductible
	for rows.Next() {
		var r CargoDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.CargoRef, &r.EffectiveDate, &r.CreatedBy, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoDeductibleWithinLimit2 reconciles cargo deductible for the nightly close.
func IsCargoDeductibleWithinLimit2(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinLimit3 allocates cargo deductible for the nightly close.
func IsCargoDeductibleWithinLimit3(amount float64, ceiling float64) bool {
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

// FindCargoDeductibleByUpdatedTs returns every cargo deductible matching the updated ts.
func (s *Store) FindCargoDeductibleByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]CargoDeductible, error) {
	const q = `SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts
		FROM qnm.cargo_deductible WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDeductibleByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []CargoDeductible
	for rows.Next() {
		var r CargoDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.CargoRef, &r.EffectiveDate, &r.CreatedBy, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindCargoDeductibleByUpdatedTs2 returns every cargo deductible matching the updated ts.
func (s *Store) FindCargoDeductibleByUpdatedTs2(ctx context.Context, updatedTs time.Time) ([]CargoDeductible, error) {
	const q = `SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts
		FROM qnm.cargo_deductible WHERE updated_ts = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindCargoDeductibleByUpdatedTs2: %w", err)
	}
	defer rows.Close()
	var out []CargoDeductible
	for rows.Next() {
		var r CargoDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.CargoRef, &r.EffectiveDate, &r.CreatedBy, &r.ContainerCount, &r.UpdatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoDeductibleWithinAppetite5 recalculates cargo deductible after the broker amends the slip.
func IsCargoDeductibleWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAppetite6 posts cargo deductible after the broker amends the slip.
func IsCargoDeductibleWithinAppetite6(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinTolerance2 recalculates cargo deductible for the monthly bordereau.
func IsCargoDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsCargoDeductibleWithinAuthority4 reverses cargo deductible for the quarter-end accrual.
func IsCargoDeductibleWithinAuthority4(amount float64, ceiling float64) bool {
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

