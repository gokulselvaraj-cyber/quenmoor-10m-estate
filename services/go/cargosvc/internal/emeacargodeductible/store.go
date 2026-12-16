// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package emeacargodeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea cargo deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaCargoDeductibleByDeductibleNo returns every emea cargo deductible matching the deductible no.
func (s *Store) FindEmeaCargoDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]EmeaCargoDeductible, error) {
	const q = `SELECT deductible_no, cargo_ref, effective_date, quantity, voyage_ref, treaty_ref
		FROM qnm.emea_cargo_deductible WHERE deductible_no = $1 ORDER BY cargo_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoDeductible
	for rows.Next() {
		var r EmeaCargoDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.CargoRef, &r.EffectiveDate, &r.Quantity, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaCargoDeductibleBySumInsured returns every emea cargo deductible matching the sum insured.
func (s *Store) FindEmeaCargoDeductibleBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaCargoDeductible, error) {
	const q = `SELECT deductible_no, cargo_ref, effective_date, quantity, voyage_ref, treaty_ref
		FROM qnm.emea_cargo_deductible WHERE sum_insured = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaCargoDeductibleBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaCargoDeductible
	for rows.Next() {
		var r EmeaCargoDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.CargoRef, &r.EffectiveDate, &r.Quantity, &r.VoyageRef, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaCargoDeductibleWithinTolerance2 loads emea cargo deductible for the nightly close.
func IsEmeaCargoDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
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

// IsEmeaCargoDeductibleWithinAppetite2 loads emea cargo deductible once the treaty year rolls over.
func IsEmeaCargoDeductibleWithinAppetite2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

