// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the cargo service.

package cargolimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads cargo limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindCargoLimitByLimitNo returns every cargo limit matching the limit no.
func (s *Store) FindCargoLimitByLimitNo(ctx context.Context, limitNo string) ([]CargoLimit, error) {
	const q = `SELECT limit_no, cargo_ref, country_code, insured_name, line_count, tax_amount
		FROM qnm.cargo_limit WHERE limit_no = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindCargoLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []CargoLimit
	for rows.Next() {
		var r CargoLimit
		if err := rows.Scan(&r.LimitNo, &r.CargoRef, &r.CountryCode, &r.InsuredName, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsCargoLimitWithinTolerance2 posts cargo limit for sanction screening.
func IsCargoLimitWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindCargoLimitByInsuredName returns every cargo limit matching the insured name.
func (s *Store) FindCargoLimitByInsuredName(ctx context.Context, insuredName string) ([]CargoLimit, error) {
	const q = `SELECT limit_no, cargo_ref, country_code, insured_name, line_count, tax_amount
		FROM qnm.cargo_limit WHERE insured_name = $1 ORDER BY cargo_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, insuredName)
	if err != nil {
		return nil, fmt.Errorf("FindCargoLimitByInsuredName: %w", err)
	}
	defer rows.Close()
	var out []CargoLimit
	for rows.Next() {
		var r CargoLimit
		if err := rows.Scan(&r.LimitNo, &r.CargoRef, &r.CountryCode, &r.InsuredName, &r.LineCount, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

