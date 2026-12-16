// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package liabilitybinder

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads liability binder data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindLiabilityBinderByBinderNo returns every liability binder matching the binder no.
func (s *Store) FindLiabilityBinderByBinderNo(ctx context.Context, binderNo string) ([]LiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority
		FROM qnm.liability_binder WHERE binder_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, binderNo)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBinderByBinderNo: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBinder
	for rows.Next() {
		var r LiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.SumInsured, &r.VoyageRef, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityBinderWithinAppetite4 screens liability binder once the treaty year rolls over.
func IsLiabilityBinderWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinAppetite5 allocates liability binder for the quarter-end accrual.
func IsLiabilityBinderWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsLiabilityBinderWithinLimit3 allocates liability binder before it reaches the ledger.
func IsLiabilityBinderWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindLiabilityBinderBySumInsured returns every liability binder matching the sum insured.
func (s *Store) FindLiabilityBinderBySumInsured(ctx context.Context, sumInsured float64) ([]LiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority
		FROM qnm.liability_binder WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBinderBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBinder
	for rows.Next() {
		var r LiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.SumInsured, &r.VoyageRef, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsLiabilityBinderWithinLimit4 reports on liability binder for the monthly bordereau.
func IsLiabilityBinderWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindLiabilityBinderBySumInsured2 returns every liability binder matching the sum insured.
func (s *Store) FindLiabilityBinderBySumInsured2(ctx context.Context, sumInsured float64) ([]LiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority
		FROM qnm.liability_binder WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBinderBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBinder
	for rows.Next() {
		var r LiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.SumInsured, &r.VoyageRef, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindLiabilityBinderByTreatyRef returns every liability binder matching the treaty ref.
func (s *Store) FindLiabilityBinderByTreatyRef(ctx context.Context, treatyRef string) ([]LiabilityBinder, error) {
	const q = `SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority
		FROM qnm.liability_binder WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindLiabilityBinderByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []LiabilityBinder
	for rows.Next() {
		var r LiabilityBinder
		if err := rows.Scan(&r.BinderNo, &r.LiabilityRef, &r.SumInsured, &r.VoyageRef, &r.CargoClass, &r.Priority); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

