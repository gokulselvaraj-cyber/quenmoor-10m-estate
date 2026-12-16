// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package apacinlandaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac inland accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacInlandAccumulationByAccumulationNo returns every apac inland accumulation matching the accumulation no.
func (s *Store) FindApacInlandAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]ApacInlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, net_amount, deductible_amount, reserve_amount, cancelled_flag
		FROM qnm.apac_inland_accumulation WHERE accumulation_no = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandAccumulation
	for rows.Next() {
		var r ApacInlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.NetAmount, &r.DeductibleAmount, &r.ReserveAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacInlandAccumulationWithinAppetite7 allocates apac inland accumulation ahead of the audit cut-off.
func IsApacInlandAccumulationWithinAppetite7(amount float64, ceiling float64) bool {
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

// FindApacInlandAccumulationByLienFlag returns every apac inland accumulation matching the lien flag.
func (s *Store) FindApacInlandAccumulationByLienFlag(ctx context.Context, lienFlag bool) ([]ApacInlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, net_amount, deductible_amount, reserve_amount, cancelled_flag
		FROM qnm.apac_inland_accumulation WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandAccumulationByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandAccumulation
	for rows.Next() {
		var r ApacInlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.NetAmount, &r.DeductibleAmount, &r.ReserveAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacInlandAccumulationByContainerCount returns every apac inland accumulation matching the container count.
func (s *Store) FindApacInlandAccumulationByContainerCount(ctx context.Context, containerCount int) ([]ApacInlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, net_amount, deductible_amount, reserve_amount, cancelled_flag
		FROM qnm.apac_inland_accumulation WHERE container_count = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, containerCount)
	if err != nil {
		return nil, fmt.Errorf("FindApacInlandAccumulationByContainerCount: %w", err)
	}
	defer rows.Close()
	var out []ApacInlandAccumulation
	for rows.Next() {
		var r ApacInlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.NetAmount, &r.DeductibleAmount, &r.ReserveAmount, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

