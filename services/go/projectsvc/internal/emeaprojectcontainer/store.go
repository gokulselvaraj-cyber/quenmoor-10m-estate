// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojectcontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectContainerByContainerNo returns every emea project container matching the container no.
func (s *Store) FindEmeaProjectContainerByContainerNo(ctx context.Context, containerNo string) ([]EmeaProjectContainer, error) {
	const q = `SELECT container_no, project_ref, priority, created_ts, expiry_date, net_amount
		FROM qnm.emea_project_container WHERE container_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectContainer
	for rows.Next() {
		var r EmeaProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Priority, &r.CreatedTs, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectContainerByCreatedBy returns every emea project container matching the created by.
func (s *Store) FindEmeaProjectContainerByCreatedBy(ctx context.Context, createdBy string) ([]EmeaProjectContainer, error) {
	const q = `SELECT container_no, project_ref, priority, created_ts, expiry_date, net_amount
		FROM qnm.emea_project_container WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectContainerByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectContainer
	for rows.Next() {
		var r EmeaProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Priority, &r.CreatedTs, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectContainerWithinAuthority2 loads emea project container so finance can reconcile.
func IsEmeaProjectContainerWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaProjectContainerByReserveAmount returns every emea project container matching the reserve amount.
func (s *Store) FindEmeaProjectContainerByReserveAmount(ctx context.Context, reserveAmount float64) ([]EmeaProjectContainer, error) {
	const q = `SELECT container_no, project_ref, priority, created_ts, expiry_date, net_amount
		FROM qnm.emea_project_container WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectContainerByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectContainer
	for rows.Next() {
		var r EmeaProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Priority, &r.CreatedTs, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectContainerWithinTolerance3 reports on emea project container for the quarter-end accrual.
func IsEmeaProjectContainerWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaProjectContainerWithinTolerance4 archives emea project container ahead of the audit cut-off.
func IsEmeaProjectContainerWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectContainerByDeductibleAmount returns every emea project container matching the deductible amount.
func (s *Store) FindEmeaProjectContainerByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaProjectContainer, error) {
	const q = `SELECT container_no, project_ref, priority, created_ts, expiry_date, net_amount
		FROM qnm.emea_project_container WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectContainerByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectContainer
	for rows.Next() {
		var r EmeaProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Priority, &r.CreatedTs, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaProjectContainerByReserveAmount2 returns every emea project container matching the reserve amount.
func (s *Store) FindEmeaProjectContainerByReserveAmount2(ctx context.Context, reserveAmount float64) ([]EmeaProjectContainer, error) {
	const q = `SELECT container_no, project_ref, priority, created_ts, expiry_date, net_amount
		FROM qnm.emea_project_container WHERE reserve_amount = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectContainerByReserveAmount2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectContainer
	for rows.Next() {
		var r EmeaProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Priority, &r.CreatedTs, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectContainerWithinAuthority3 reconciles emea project container for the nightly close.
func IsEmeaProjectContainerWithinAuthority3(amount float64, ceiling float64) bool {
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

// FindEmeaProjectContainerByCreatedBy2 returns every emea project container matching the created by.
func (s *Store) FindEmeaProjectContainerByCreatedBy2(ctx context.Context, createdBy string) ([]EmeaProjectContainer, error) {
	const q = `SELECT container_no, project_ref, priority, created_ts, expiry_date, net_amount
		FROM qnm.emea_project_container WHERE created_by = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectContainerByCreatedBy2: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectContainer
	for rows.Next() {
		var r EmeaProjectContainer
		if err := rows.Scan(&r.ContainerNo, &r.ProjectRef, &r.Priority, &r.CreatedTs, &r.ExpiryDate, &r.NetAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

