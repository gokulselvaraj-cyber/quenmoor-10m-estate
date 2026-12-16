// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package inlandinstalment

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads inland instalment data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindInlandInstalmentByInstalmentNo returns every inland instalment matching the instalment no.
func (s *Store) FindInlandInstalmentByInstalmentNo(ctx context.Context, instalmentNo string) ([]InlandInstalment, error) {
	const q = `SELECT instalment_no, inland_ref, country_code, sum_insured, insured_name, rate_pct
		FROM qnm.inland_instalment WHERE instalment_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, instalmentNo)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInstalmentByInstalmentNo: %w", err)
	}
	defer rows.Close()
	var out []InlandInstalment
	for rows.Next() {
		var r InlandInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.InlandRef, &r.CountryCode, &r.SumInsured, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandInstalmentWithinAppetite5 reverses inland instalment for the quarter-end accrual.
func IsInlandInstalmentWithinAppetite5(amount float64, ceiling float64) bool {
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

// FindInlandInstalmentByStatusCode returns every inland instalment matching the status code.
func (s *Store) FindInlandInstalmentByStatusCode(ctx context.Context, statusCode string) ([]InlandInstalment, error) {
	const q = `SELECT instalment_no, inland_ref, country_code, sum_insured, insured_name, rate_pct
		FROM qnm.inland_instalment WHERE status_code = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInstalmentByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []InlandInstalment
	for rows.Next() {
		var r InlandInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.InlandRef, &r.CountryCode, &r.SumInsured, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsInlandInstalmentWithinAuthority6 allocates inland instalment for the nightly close.
func IsInlandInstalmentWithinAuthority6(amount float64, ceiling float64) bool {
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

// FindInlandInstalmentByDeductibleAmount returns every inland instalment matching the deductible amount.
func (s *Store) FindInlandInstalmentByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]InlandInstalment, error) {
	const q = `SELECT instalment_no, inland_ref, country_code, sum_insured, insured_name, rate_pct
		FROM qnm.inland_instalment WHERE deductible_amount = $1 ORDER BY inland_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindInlandInstalmentByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []InlandInstalment
	for rows.Next() {
		var r InlandInstalment
		if err := rows.Scan(&r.InstalmentNo, &r.InlandRef, &r.CountryCode, &r.SumInsured, &r.InsuredName, &r.RatePct); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

