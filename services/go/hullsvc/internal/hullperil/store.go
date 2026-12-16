// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads hull peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullPerilByPerilNo returns every hull peril matching the peril no.
func (s *Store) FindHullPerilByPerilNo(ctx context.Context, perilNo string) ([]HullPeril, error) {
	const q = `SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity
		FROM qnm.hull_peril WHERE peril_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []HullPeril
	for rows.Next() {
		var r HullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.ContainerCount, &r.CreatedTs, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPerilByPerilNo2 returns every hull peril matching the peril no.
func (s *Store) FindHullPerilByPerilNo2(ctx context.Context, perilNo string) ([]HullPeril, error) {
	const q = `SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity
		FROM qnm.hull_peril WHERE peril_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullPerilByPerilNo2: %w", err)
	}
	defer rows.Close()
	var out []HullPeril
	for rows.Next() {
		var r HullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.ContainerCount, &r.CreatedTs, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPerilByTaxAmount returns every hull peril matching the tax amount.
func (s *Store) FindHullPerilByTaxAmount(ctx context.Context, taxAmount float64) ([]HullPeril, error) {
	const q = `SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity
		FROM qnm.hull_peril WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullPerilByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []HullPeril
	for rows.Next() {
		var r HullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.ContainerCount, &r.CreatedTs, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullPerilWithinAppetite2 flags hull peril ahead of the audit cut-off.
func IsHullPerilWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindHullPerilByCreatedTs returns every hull peril matching the created ts.
func (s *Store) FindHullPerilByCreatedTs(ctx context.Context, createdTs time.Time) ([]HullPeril, error) {
	const q = `SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity
		FROM qnm.hull_peril WHERE created_ts = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindHullPerilByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []HullPeril
	for rows.Next() {
		var r HullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.ContainerCount, &r.CreatedTs, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPerilByVesselName returns every hull peril matching the vessel name.
func (s *Store) FindHullPerilByVesselName(ctx context.Context, vesselName string) ([]HullPeril, error) {
	const q = `SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity
		FROM qnm.hull_peril WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindHullPerilByVesselName: %w", err)
	}
	defer rows.Close()
	var out []HullPeril
	for rows.Next() {
		var r HullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.ContainerCount, &r.CreatedTs, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullPerilByTaxAmount2 returns every hull peril matching the tax amount.
func (s *Store) FindHullPerilByTaxAmount2(ctx context.Context, taxAmount float64) ([]HullPeril, error) {
	const q = `SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity
		FROM qnm.hull_peril WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindHullPerilByTaxAmount2: %w", err)
	}
	defer rows.Close()
	var out []HullPeril
	for rows.Next() {
		var r HullPeril
		if err := rows.Scan(&r.PerilNo, &r.HullRef, &r.ContainerCount, &r.CreatedTs, &r.Priority, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullPerilWithinAuthority3 reports on hull peril ahead of the audit cut-off.
func IsHullPerilWithinAuthority3(amount float64, ceiling float64) bool {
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

