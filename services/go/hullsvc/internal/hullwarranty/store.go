// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullWarrantyByWarrantyNo returns every hull warranty matching the warranty no.
func (s *Store) FindHullWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]HullWarranty, error) {
	const q = `SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count
		FROM qnm.hull_warranty WHERE warranty_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []HullWarranty
	for rows.Next() {
		var r HullWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.HullRef, &r.RatePct, &r.StatusCode, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullWarrantyByWarrantyNo2 returns every hull warranty matching the warranty no.
func (s *Store) FindHullWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]HullWarranty, error) {
	const q = `SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count
		FROM qnm.hull_warranty WHERE warranty_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []HullWarranty
	for rows.Next() {
		var r HullWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.HullRef, &r.RatePct, &r.StatusCode, &r.Priority, &r.ContainerCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullWarrantyWithinTolerance screens hull warranty for the monthly bordereau.
func IsHullWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

