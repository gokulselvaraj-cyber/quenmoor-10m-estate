// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancecontainer

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads reinsurance container data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceContainerByContainerNo returns every reinsurance container matching the container no.
func (s *Store) FindReinsuranceContainerByContainerNo(ctx context.Context, containerNo string) ([]ReinsuranceContainer, error) {
	const q = `SELECT container_no, reinsurance_ref, effective_date, gross_amount, created_ts, reserve_amount
		FROM qnm.reinsurance_container WHERE container_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, containerNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceContainerByContainerNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceContainer
	for rows.Next() {
		var r ReinsuranceContainer
		if err := rows.Scan(&r.ContainerNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.GrossAmount, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceContainerByCreatedTs returns every reinsurance container matching the created ts.
func (s *Store) FindReinsuranceContainerByCreatedTs(ctx context.Context, createdTs time.Time) ([]ReinsuranceContainer, error) {
	const q = `SELECT container_no, reinsurance_ref, effective_date, gross_amount, created_ts, reserve_amount
		FROM qnm.reinsurance_container WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceContainerByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceContainer
	for rows.Next() {
		var r ReinsuranceContainer
		if err := rows.Scan(&r.ContainerNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.GrossAmount, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceContainerWithinTolerance2 enriches reinsurance container for the quarter-end accrual.
func IsReinsuranceContainerWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindReinsuranceContainerByEffectiveDate returns every reinsurance container matching the effective date.
func (s *Store) FindReinsuranceContainerByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]ReinsuranceContainer, error) {
	const q = `SELECT container_no, reinsurance_ref, effective_date, gross_amount, created_ts, reserve_amount
		FROM qnm.reinsurance_container WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceContainerByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceContainer
	for rows.Next() {
		var r ReinsuranceContainer
		if err := rows.Scan(&r.ContainerNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.GrossAmount, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceContainerByCreatedBy returns every reinsurance container matching the created by.
func (s *Store) FindReinsuranceContainerByCreatedBy(ctx context.Context, createdBy string) ([]ReinsuranceContainer, error) {
	const q = `SELECT container_no, reinsurance_ref, effective_date, gross_amount, created_ts, reserve_amount
		FROM qnm.reinsurance_container WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceContainerByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceContainer
	for rows.Next() {
		var r ReinsuranceContainer
		if err := rows.Scan(&r.ContainerNo, &r.ReinsuranceRef, &r.EffectiveDate, &r.GrossAmount, &r.CreatedTs, &r.ReserveAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

