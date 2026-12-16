// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilityexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityExcessByExcessNo returns every liability excess matching the excess no.
func (s *Store) FindLiabilityExcessByExcessNo(ctx context.Context, excessNo string) ([]LiabilityExcess, error) {
	const q = `SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity
		FROM qnm.liability_excess WHERE excess_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExcess
	for rows.Next() {
		var r LiabilityExcess
		if err := rows.Scan(&r.ExcessNo, &r.LiabilityRef, &r.VoyageRef, &r.SurveyorRef, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityExcessWithinAppetite5 reverses liability excess for the monthly bordereau.
func IsLiabilityExcessWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsLiabilityExcessWithinLimit3 re-rates liability excess before it reaches the ledger.
func IsLiabilityExcessWithinLimit3(amount float64, ceiling float64) bool {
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

// FindLiabilityExcessByQuantity returns every liability excess matching the quantity.
func (s *Store) FindLiabilityExcessByQuantity(ctx context.Context, quantity int) ([]LiabilityExcess, error) {
	const q = `SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity
		FROM qnm.liability_excess WHERE quantity = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExcessByQuantity: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExcess
	for rows.Next() {
		var r LiabilityExcess
		if err := rows.Scan(&r.ExcessNo, &r.LiabilityRef, &r.VoyageRef, &r.SurveyorRef, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityExcessByGrossWeightKg returns every liability excess matching the gross weight kg.
func (s *Store) FindLiabilityExcessByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]LiabilityExcess, error) {
	const q = `SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity
		FROM qnm.liability_excess WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityExcessByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []LiabilityExcess
	for rows.Next() {
		var r LiabilityExcess
		if err := rows.Scan(&r.ExcessNo, &r.LiabilityRef, &r.VoyageRef, &r.SurveyorRef, &r.StatusCode, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

