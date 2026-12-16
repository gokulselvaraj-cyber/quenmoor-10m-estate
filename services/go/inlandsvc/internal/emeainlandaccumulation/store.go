// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandAccumulationByAccumulationNo returns every emea inland accumulation matching the accumulation no.
func (s *Store) FindEmeaInlandAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaInlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, reserve_amount, lien_flag, broker_ref, quantity
		FROM qnm.emea_inland_accumulation WHERE accumulation_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAccumulation
	for rows.Next() {
		var r EmeaInlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.ReserveAmount, &r.LienFlag, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandAccumulationByCreatedBy returns every emea inland accumulation matching the created by.
func (s *Store) FindEmeaInlandAccumulationByCreatedBy(ctx context.Context, createdBy string) ([]EmeaInlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, reserve_amount, lien_flag, broker_ref, quantity
		FROM qnm.emea_inland_accumulation WHERE created_by = $1 ORDER BY inland_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAccumulationByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAccumulation
	for rows.Next() {
		var r EmeaInlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.ReserveAmount, &r.LienFlag, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandAccumulationByLienFlag returns every emea inland accumulation matching the lien flag.
func (s *Store) FindEmeaInlandAccumulationByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaInlandAccumulation, error) {
	const q = `SELECT accumulation_no, inland_ref, reserve_amount, lien_flag, broker_ref, quantity
		FROM qnm.emea_inland_accumulation WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAccumulationByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAccumulation
	for rows.Next() {
		var r EmeaInlandAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.InlandRef, &r.ReserveAmount, &r.LienFlag, &r.BrokerRef, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandAccumulationWithinAppetite3 reports on emea inland accumulation when the surveyor report arrives.
func IsEmeaInlandAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

