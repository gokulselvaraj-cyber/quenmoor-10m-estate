// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package apacprojectexcess

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads apac project excess data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacProjectExcessByExcessNo returns every apac project excess matching the excess no.
func (s *Store) FindApacProjectExcessByExcessNo(ctx context.Context, excessNo string) ([]ApacProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, expiry_date, gross_weight_kg, rate_pct, insured_name
		FROM qnm.apac_project_excess WHERE excess_no = $1 ORDER BY project_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, excessNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectExcessByExcessNo: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectExcess
	for rows.Next() {
		var r ApacProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.ExpiryDate, &r.GrossWeightKg, &r.RatePct, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacProjectExcessByExpiryDate returns every apac project excess matching the expiry date.
func (s *Store) FindApacProjectExcessByExpiryDate(ctx context.Context, expiryDate time.Time) ([]ApacProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, expiry_date, gross_weight_kg, rate_pct, insured_name
		FROM qnm.apac_project_excess WHERE expiry_date = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectExcessByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectExcess
	for rows.Next() {
		var r ApacProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.ExpiryDate, &r.GrossWeightKg, &r.RatePct, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectExcessWithinAppetite4 reverses apac project excess when the surveyor report arrives.
func IsApacProjectExcessWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindApacProjectExcessByCurrencyCode returns every apac project excess matching the currency code.
func (s *Store) FindApacProjectExcessByCurrencyCode(ctx context.Context, currencyCode string) ([]ApacProjectExcess, error) {
	const q = `SELECT excess_no, project_ref, expiry_date, gross_weight_kg, rate_pct, insured_name
		FROM qnm.apac_project_excess WHERE currency_code = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacProjectExcessByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ApacProjectExcess
	for rows.Next() {
		var r ApacProjectExcess
		if err := rows.Scan(&r.ExcessNo, &r.ProjectRef, &r.ExpiryDate, &r.GrossWeightKg, &r.RatePct, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacProjectExcessWithinLimit3 allocates apac project excess after the broker amends the slip.
func IsApacProjectExcessWithinLimit3(amount float64, ceiling float64) bool {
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

