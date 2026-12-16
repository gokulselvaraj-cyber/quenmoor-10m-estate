// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandport

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac inland port data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandPortByPortNo returns every apac inland port matching the port no.
func (s *Store) FindApacInlandPortByPortNo(ctx context.Context, portNo string) ([]ApacInlandPort, error) {
	const q = `SELECT port_no, inland_ref, created_ts, cargo_class, deductible_amount, contact_email
		FROM qnm.apac_inland_port WHERE port_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, portNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandPortByPortNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandPort
	for rows.Next() {
		var r ApacInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.CreatedTs, &r.CargoClass, &r.DeductibleAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandPortByCreatedBy returns every apac inland port matching the created by.
func (s *Store) FindApacInlandPortByCreatedBy(ctx context.Context, createdBy string) ([]ApacInlandPort, error) {
	const q = `SELECT port_no, inland_ref, created_ts, cargo_class, deductible_amount, contact_email
		FROM qnm.apac_inland_port WHERE created_by = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandPortByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandPort
	for rows.Next() {
		var r ApacInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.CreatedTs, &r.CargoClass, &r.DeductibleAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandPortWithinLimit2 re-rates apac inland port so finance can reconcile.
func IsApacInlandPortWithinLimit2(amount float64, ceiling float64) bool {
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

// FindApacInlandPortByPerilCode returns every apac inland port matching the peril code.
func (s *Store) FindApacInlandPortByPerilCode(ctx context.Context, perilCode string) ([]ApacInlandPort, error) {
	const q = `SELECT port_no, inland_ref, created_ts, cargo_class, deductible_amount, contact_email
		FROM qnm.apac_inland_port WHERE peril_code = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, perilCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandPortByPerilCode: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandPort
	for rows.Next() {
		var r ApacInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.CreatedTs, &r.CargoClass, &r.DeductibleAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandPortWithinAppetite archives apac inland port after the broker amends the slip.
func IsApacInlandPortWithinAppetite(amount float64, ceiling float64) bool {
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

// FindApacInlandPortByCreatedBy2 returns every apac inland port matching the created by.
func (s *Store) FindApacInlandPortByCreatedBy2(ctx context.Context, createdBy string) ([]ApacInlandPort, error) {
	const q = `SELECT port_no, inland_ref, created_ts, cargo_class, deductible_amount, contact_email
		FROM qnm.apac_inland_port WHERE created_by = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandPortByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandPort
	for rows.Next() {
		var r ApacInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.CreatedTs, &r.CargoClass, &r.DeductibleAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandPortByContactEmail returns every apac inland port matching the contact email.
func (s *Store) FindApacInlandPortByContactEmail(ctx context.Context, contactEmail string) ([]ApacInlandPort, error) {
	const q = `SELECT port_no, inland_ref, created_ts, cargo_class, deductible_amount, contact_email
		FROM qnm.apac_inland_port WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandPortByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandPort
	for rows.Next() {
		var r ApacInlandPort
		if err := rows.Scan(&r.PortNo, &r.InlandRef, &r.CreatedTs, &r.CargoClass, &r.DeductibleAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandPortWithinAuthority2 recalculates apac inland port for sanction screening.
func IsApacInlandPortWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

