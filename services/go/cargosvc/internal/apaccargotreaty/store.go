// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package apaccargotreaty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac cargo treaty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacCargoTreatyByTreatyNo returns every apac cargo treaty matching the treaty no.
func (s *Store) FindApacCargoTreatyByTreatyNo(ctx context.Context, treatyNo string) ([]ApacCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, priority, gross_amount, status_code, remarks
		FROM qnm.apac_cargo_treaty WHERE treaty_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoTreatyByTreatyNo: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoTreaty
	for rows.Next() {
		var r ApacCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.Priority, &r.GrossAmount, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacCargoTreatyWithinAppetite2 reverses apac cargo treaty ahead of the audit cut-off.
func IsApacCargoTreatyWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacCargoTreatyByPriority returns every apac cargo treaty matching the priority.
func (s *Store) FindApacCargoTreatyByPriority(ctx context.Context, priority int) ([]ApacCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, priority, gross_amount, status_code, remarks
		FROM qnm.apac_cargo_treaty WHERE priority = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoTreatyByPriority: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoTreaty
	for rows.Next() {
		var r ApacCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.Priority, &r.GrossAmount, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoTreatyByEffectiveDate returns every apac cargo treaty matching the effective date.
func (s *Store) FindApacCargoTreatyByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ApacCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, priority, gross_amount, status_code, remarks
		FROM qnm.apac_cargo_treaty WHERE effective_date = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoTreatyByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoTreaty
	for rows.Next() {
		var r ApacCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.Priority, &r.GrossAmount, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoTreatyByStatusCode returns every apac cargo treaty matching the status code.
func (s *Store) FindApacCargoTreatyByStatusCode(ctx context.Context, statusCode string) ([]ApacCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, priority, gross_amount, status_code, remarks
		FROM qnm.apac_cargo_treaty WHERE status_code = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoTreatyByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoTreaty
	for rows.Next() {
		var r ApacCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.Priority, &r.GrossAmount, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacCargoTreatyByCreatedBy returns every apac cargo treaty matching the created by.
func (s *Store) FindApacCargoTreatyByCreatedBy(ctx context.Context, createdBy string) ([]ApacCargoTreaty, error) {
	const q = `SELECT treaty_no, cargo_ref, priority, gross_amount, status_code, remarks
		FROM qnm.apac_cargo_treaty WHERE created_by = $1 ORDER BY cargo_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacCargoTreatyByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacCargoTreaty
	for rows.Next() {
		var r ApacCargoTreaty
		if err := rows.Scan(&r.TreatyNo, &r.CargoRef, &r.Priority, &r.GrossAmount, &r.StatusCode, &r.Remarks); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

