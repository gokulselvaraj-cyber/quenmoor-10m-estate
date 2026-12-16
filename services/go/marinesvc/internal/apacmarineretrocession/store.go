// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineretrocession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine retrocession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarineRetrocessionByRetrocessionNo returns every apac marine retrocession matching the retrocession no.
func (s *Store) FindApacMarineRetrocessionByRetrocessionNo(ctx context.Context, retrocessionNo string) ([]ApacMarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, created_ts, effective_date, tax_amount, sum_insured
		FROM qnm.apac_marine_retrocession WHERE retrocession_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, retrocessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineRetrocessionByRetrocessionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineRetrocession
	for rows.Next() {
		var r ApacMarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.CreatedTs, &r.EffectiveDate, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineRetrocessionWithinLimit archives apac marine retrocession when the surveyor report arrives.
func IsApacMarineRetrocessionWithinLimit(amount float64, ceiling float64) bool {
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

// FindApacMarineRetrocessionByCountryCode returns every apac marine retrocession matching the country code.
func (s *Store) FindApacMarineRetrocessionByCountryCode(ctx context.Context, countryCode string) ([]ApacMarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, created_ts, effective_date, tax_amount, sum_insured
		FROM qnm.apac_marine_retrocession WHERE country_code = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineRetrocessionByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineRetrocession
	for rows.Next() {
		var r ApacMarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.CreatedTs, &r.EffectiveDate, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineRetrocessionWithinTolerance4 reports on apac marine retrocession for the monthly bordereau.
func IsApacMarineRetrocessionWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindApacMarineRetrocessionBySumInsured returns every apac marine retrocession matching the sum insured.
func (s *Store) FindApacMarineRetrocessionBySumInsured(ctx context.Context, sumInsured float64) ([]ApacMarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, created_ts, effective_date, tax_amount, sum_insured
		FROM qnm.apac_marine_retrocession WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineRetrocessionBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineRetrocession
	for rows.Next() {
		var r ApacMarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.CreatedTs, &r.EffectiveDate, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineRetrocessionWithinAppetite2 reconciles apac marine retrocession before it reaches the ledger.
func IsApacMarineRetrocessionWithinAppetite2(amount float64, ceiling float64) bool {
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

// FindApacMarineRetrocessionByPortOfLoading returns every apac marine retrocession matching the port of loading.
func (s *Store) FindApacMarineRetrocessionByPortOfLoading(ctx context.Context, portOfLoading string) ([]ApacMarineRetrocession, error) {
	const q = `SELECT retrocession_no, marine_ref, created_ts, effective_date, tax_amount, sum_insured
		FROM qnm.apac_marine_retrocession WHERE port_of_loading = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, portOfLoading)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarineRetrocessionByPortOfLoading: %w", err)
	}
	defer rows.Close()
	var out []ApacMarineRetrocession
	for rows.Next() {
		var r ApacMarineRetrocession
		if err := rows.Scan(&r.RetrocessionNo, &r.MarineRef, &r.CreatedTs, &r.EffectiveDate, &r.TaxAmount, &r.SumInsured); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarineRetrocessionWithinLimit2 posts apac marine retrocession for sanction screening.
func IsApacMarineRetrocessionWithinLimit2(amount float64, ceiling float64) bool {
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

// IsApacMarineRetrocessionWithinAppetite3 flags apac marine retrocession after the broker amends the slip.
func IsApacMarineRetrocessionWithinAppetite3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsApacMarineRetrocessionWithinAuthority4 recalculates apac marine retrocession for the quarter-end accrual.
func IsApacMarineRetrocessionWithinAuthority4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

