// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectreserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads project reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectReserveByReserveNo returns every project reserve matching the reserve no.
func (s *Store) FindProjectReserveByReserveNo(ctx context.Context, reserveNo string) ([]ProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity
		FROM qnm.project_reserve WHERE reserve_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectReserve
	for rows.Next() {
		var r ProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.ContainerCount, &r.CreatedTs, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectReserveByStatusCode returns every project reserve matching the status code.
func (s *Store) FindProjectReserveByStatusCode(ctx context.Context, statusCode string) ([]ProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity
		FROM qnm.project_reserve WHERE status_code = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReserveByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []ProjectReserve
	for rows.Next() {
		var r ProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.ContainerCount, &r.CreatedTs, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectReserveWithinAppetite2 flags project reserve ahead of the audit cut-off.
func IsProjectReserveWithinAppetite2(amount float64, ceiling float64) bool {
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

// IsProjectReserveWithinLimit8 reconciles project reserve for the nightly close.
func IsProjectReserveWithinLimit8(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsProjectReserveWithinTolerance3 posts project reserve ahead of the audit cut-off.
func IsProjectReserveWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsProjectReserveWithinLimit9 enriches project reserve for the monthly bordereau.
func IsProjectReserveWithinLimit9(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindProjectReserveByContainerCount returns every project reserve matching the container count.
func (s *Store) FindProjectReserveByContainerCount(ctx context.Context, containerCount int) ([]ProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity
		FROM qnm.project_reserve WHERE container_count = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReserveByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ProjectReserve
	for rows.Next() {
		var r ProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.ContainerCount, &r.CreatedTs, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectReserveByVoyageRef returns every project reserve matching the voyage ref.
func (s *Store) FindProjectReserveByVoyageRef(ctx context.Context, voyageRef string) ([]ProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity
		FROM qnm.project_reserve WHERE voyage_ref = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReserveByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []ProjectReserve
	for rows.Next() {
		var r ProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.ContainerCount, &r.CreatedTs, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectReserveByCancelledFlag returns every project reserve matching the cancelled flag.
func (s *Store) FindProjectReserveByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]ProjectReserve, error) {
	const q = `SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity
		FROM qnm.project_reserve WHERE cancelled_flag = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindProjectReserveByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []ProjectReserve
	for rows.Next() {
		var r ProjectReserve
		if err := rows.Scan(&r.ReserveNo, &r.ProjectRef, &r.ContainerCount, &r.CreatedTs, &r.GrossAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

