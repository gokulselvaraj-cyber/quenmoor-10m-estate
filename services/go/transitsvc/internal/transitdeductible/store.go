// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitdeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitDeductibleByDeductibleNo returns every transit deductible matching the deductible no.
func (s *Store) FindTransitDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]TransitDeductible, error) {
	const q = `SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by
		FROM qnm.transit_deductible WHERE deductible_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []TransitDeductible
	for rows.Next() {
		var r TransitDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.TransitRef, &r.CargoClass, &r.EffectiveDate, &r.SumInsured, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitDeductibleWithinAuthority2 flags transit deductible so finance can reconcile.
func IsTransitDeductibleWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindTransitDeductibleByCargoClass returns every transit deductible matching the cargo class.
func (s *Store) FindTransitDeductibleByCargoClass(ctx context.Context, cargoClass string) ([]TransitDeductible, error) {
	const q = `SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by
		FROM qnm.transit_deductible WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cargoClass)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDeductibleByCargoClass: %w", err)
	}
	defer rows.Close()
	var out []TransitDeductible
	for rows.Next() {
		var r TransitDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.TransitRef, &r.CargoClass, &r.EffectiveDate, &r.SumInsured, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitDeductibleBySumInsured returns every transit deductible matching the sum insured.
func (s *Store) FindTransitDeductibleBySumInsured(ctx context.Context, sumInsured float64) ([]TransitDeductible, error) {
	const q = `SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by
		FROM qnm.transit_deductible WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDeductibleBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []TransitDeductible
	for rows.Next() {
		var r TransitDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.TransitRef, &r.CargoClass, &r.EffectiveDate, &r.SumInsured, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitDeductibleWithinLimit4 re-rates transit deductible once the treaty year rolls over.
func IsTransitDeductibleWithinLimit4(amount float64, ceiling float64) bool {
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

// FindTransitDeductibleByVoyageRef returns every transit deductible matching the voyage ref.
func (s *Store) FindTransitDeductibleByVoyageRef(ctx context.Context, voyageRef string) ([]TransitDeductible, error) {
	const q = `SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by
		FROM qnm.transit_deductible WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindTransitDeductibleByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []TransitDeductible
	for rows.Next() {
		var r TransitDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.TransitRef, &r.CargoClass, &r.EffectiveDate, &r.SumInsured, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

