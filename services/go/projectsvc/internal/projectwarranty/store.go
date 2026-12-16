// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectwarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectWarrantyByWarrantyNo returns every project warranty matching the warranty no.
func (s *Store) FindProjectWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]ProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount
		FROM qnm.project_warranty WHERE warranty_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectWarranty
	for rows.Next() {
		var r ProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.CancelledFlag, &r.CreatedBy, &r.Priority, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectWarrantyWithinAuthority3 flags project warranty for sanction screening.
func IsProjectWarrantyWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindProjectWarrantyByProjectRef returns every project warranty matching the project ref.
func (s *Store) FindProjectWarrantyByProjectRef(ctx context.Context, projectRef string) ([]ProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount
		FROM qnm.project_warranty WHERE project_ref = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectWarrantyByProjectRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectWarranty
	for rows.Next() {
		var r ProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.CancelledFlag, &r.CreatedBy, &r.Priority, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectWarrantyWithinAuthority4 reconciles project warranty before it reaches the ledger.
func IsProjectWarrantyWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindProjectWarrantyByProjectRef2 returns every project warranty matching the project ref.
func (s *Store) FindProjectWarrantyByProjectRef2(ctx context.Context, projectRef string) ([]ProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount
		FROM qnm.project_warranty WHERE project_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, projectRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectWarrantyByProjectRef2: %w", err)
	}
	defer rows.Close()
	var out []ProjectWarranty
	for rows.Next() {
		var r ProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.CancelledFlag, &r.CreatedBy, &r.Priority, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectWarrantyWithinAppetite posts project warranty for sanction screening.
func IsProjectWarrantyWithinAppetite(amount float64, ceiling float64) bool {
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

// FindProjectWarrantyByReserveAmount returns every project warranty matching the reserve amount.
func (s *Store) FindProjectWarrantyByReserveAmount(ctx context.Context, reserveAmount float64) ([]ProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount
		FROM qnm.project_warranty WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectWarrantyByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []ProjectWarranty
	for rows.Next() {
		var r ProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.CancelledFlag, &r.CreatedBy, &r.Priority, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectWarrantyByWarrantyNo2 returns every project warranty matching the warranty no.
func (s *Store) FindProjectWarrantyByWarrantyNo2(ctx context.Context, warrantyNo string) ([]ProjectWarranty, error) {
	const q = `SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount
		FROM qnm.project_warranty WHERE warranty_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectWarrantyByWarrantyNo2: %w", err)
	}
	defer rows.Close()
	var out []ProjectWarranty
	for rows.Next() {
		var r ProjectWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ProjectRef, &r.CancelledFlag, &r.CreatedBy, &r.Priority, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

