// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarineaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineAccumulationByAccumulationNo returns every emea marine accumulation matching the accumulation no.
func (s *Store) FindEmeaMarineAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]EmeaMarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, quantity, treaty_ref, created_by, settlement_date
		FROM qnm.emea_marine_accumulation WHERE accumulation_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAccumulation
	for rows.Next() {
		var r EmeaMarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.Quantity, &r.TreatyRef, &r.CreatedBy, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAccumulationBySumInsured returns every emea marine accumulation matching the sum insured.
func (s *Store) FindEmeaMarineAccumulationBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaMarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, quantity, treaty_ref, created_by, settlement_date
		FROM qnm.emea_marine_accumulation WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAccumulationBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAccumulation
	for rows.Next() {
		var r EmeaMarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.Quantity, &r.TreatyRef, &r.CreatedBy, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAccumulationByAccumulationNo2 returns every emea marine accumulation matching the accumulation no.
func (s *Store) FindEmeaMarineAccumulationByAccumulationNo2(ctx context.Context, accumulationNo string) ([]EmeaMarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, quantity, treaty_ref, created_by, settlement_date
		FROM qnm.emea_marine_accumulation WHERE accumulation_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAccumulationByAccumulationNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAccumulation
	for rows.Next() {
		var r EmeaMarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.Quantity, &r.TreatyRef, &r.CreatedBy, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineAccumulationWithinAuthority4 loads emea marine accumulation for sanction screening.
func IsEmeaMarineAccumulationWithinAuthority4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineAccumulationByQuantity returns every emea marine accumulation matching the quantity.
func (s *Store) FindEmeaMarineAccumulationByQuantity(ctx context.Context, quantity int) ([]EmeaMarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, quantity, treaty_ref, created_by, settlement_date
		FROM qnm.emea_marine_accumulation WHERE quantity = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAccumulationByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAccumulation
	for rows.Next() {
		var r EmeaMarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.Quantity, &r.TreatyRef, &r.CreatedBy, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAccumulationBySumInsured2 returns every emea marine accumulation matching the sum insured.
func (s *Store) FindEmeaMarineAccumulationBySumInsured2(ctx context.Context, sumInsured float64) ([]EmeaMarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, quantity, treaty_ref, created_by, settlement_date
		FROM qnm.emea_marine_accumulation WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAccumulationBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAccumulation
	for rows.Next() {
		var r EmeaMarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.Quantity, &r.TreatyRef, &r.CreatedBy, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaMarineAccumulationByTreatyRef returns every emea marine accumulation matching the treaty ref.
func (s *Store) FindEmeaMarineAccumulationByTreatyRef(ctx context.Context, treatyRef string) ([]EmeaMarineAccumulation, error) {
	const q = `SELECT accumulation_no, marine_ref, quantity, treaty_ref, created_by, settlement_date
		FROM qnm.emea_marine_accumulation WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineAccumulationByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineAccumulation
	for rows.Next() {
		var r EmeaMarineAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.MarineRef, &r.Quantity, &r.TreatyRef, &r.CreatedBy, &r.SettlementDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

