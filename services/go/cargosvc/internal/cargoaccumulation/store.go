// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargoaccumulation

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo accumulation data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoAccumulationByAccumulationNo returns every cargo accumulation matching the accumulation no.
func (s *Store) FindCargoAccumulationByAccumulationNo(ctx context.Context, accumulationNo string) ([]CargoAccumulation, error) {
	const q = `SELECT accumulation_no, cargo_ref, sum_insured, deductible_amount, port_of_loading, gross_weight_kg
		FROM qnm.cargo_accumulation WHERE accumulation_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, accumulationNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAccumulationByAccumulationNo: %w", err)
	}
	defer rows.Close()
	var out []CargoAccumulation
	for rows.Next() {
		var r CargoAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.CargoRef, &r.SumInsured, &r.DeductibleAmount, &r.PortOfLoading, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoAccumulationWithinAppetite3 enriches cargo accumulation for the quarter-end accrual.
func IsCargoAccumulationWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindCargoAccumulationByDeductibleAmount returns every cargo accumulation matching the deductible amount.
func (s *Store) FindCargoAccumulationByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]CargoAccumulation, error) {
	const q = `SELECT accumulation_no, cargo_ref, sum_insured, deductible_amount, port_of_loading, gross_weight_kg
		FROM qnm.cargo_accumulation WHERE deductible_amount = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindCargoAccumulationByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []CargoAccumulation
	for rows.Next() {
		var r CargoAccumulation
		if err := rows.Scan(&r.AccumulationNo, &r.CargoRef, &r.SumInsured, &r.DeductibleAmount, &r.PortOfLoading, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

