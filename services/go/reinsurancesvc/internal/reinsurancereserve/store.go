// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancereserve

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance reserve data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceReserveByReserveNo returns every reinsurance reserve matching the reserve no.
func (s *Store) FindReinsuranceReserveByReserveNo(ctx context.Context, reserveNo string) ([]ReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured
		FROM qnm.reinsurance_reserve WHERE reserve_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReserveByReserveNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReserve
	for rows.Next() {
		var r ReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.CargoClass, &r.SurveyorRef, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceReserveByGrossWeightKg returns every reinsurance reserve matching the gross weight kg.
func (s *Store) FindReinsuranceReserveByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured
		FROM qnm.reinsurance_reserve WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReserveByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReserve
	for rows.Next() {
		var r ReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.CargoClass, &r.SurveyorRef, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceReserveWithinAuthority2 extracts reinsurance reserve for sanction screening.
func IsReinsuranceReserveWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindReinsuranceReserveByReinsuranceRef returns every reinsurance reserve matching the reinsurance ref.
func (s *Store) FindReinsuranceReserveByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ReinsuranceReserve, error) {
	const q = `SELECT reserve_no, reinsurance_ref, gross_weight_kg, cargo_class, surveyor_ref, sum_insured
		FROM qnm.reinsurance_reserve WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceReserveByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceReserve
	for rows.Next() {
		var r ReinsuranceReserve
		if err := rows.Scan(&r.ReserveNo, &r.ReinsuranceRef, &r.GrossWeightKg, &r.CargoClass, &r.SurveyorRef, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

