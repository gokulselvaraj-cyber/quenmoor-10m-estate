// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package apacmarineperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac marine peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacMarinePerilByPerilNo returns every apac marine peril matching the peril no.
func (s *Store) FindApacMarinePerilByPerilNo(ctx context.Context, perilNo string) ([]ApacMarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, sum_insured, remarks, gross_amount, contact_email
		FROM qnm.apac_marine_peril WHERE peril_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarinePerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []ApacMarinePeril
	for rows.Next() {
		var r ApacMarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.SumInsured, &r.Remarks, &r.GrossAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarinePerilWithinAuthority recalculates apac marine peril for sanction screening.
func IsApacMarinePerilWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacMarinePerilByCurrencyCode returns every apac marine peril matching the currency code.
func (s *Store) FindApacMarinePerilByCurrencyCode(ctx context.Context, currencyCode string) ([]ApacMarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, sum_insured, remarks, gross_amount, contact_email
		FROM qnm.apac_marine_peril WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, currencyCode)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarinePerilByCurrencyCode: %w", err)
	}
	defer rows.Close()
	var out []ApacMarinePeril
	for rows.Next() {
		var r ApacMarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.SumInsured, &r.Remarks, &r.GrossAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacMarinePerilByContactEmail returns every apac marine peril matching the contact email.
func (s *Store) FindApacMarinePerilByContactEmail(ctx context.Context, contactEmail string) ([]ApacMarinePeril, error) {
	const q = `SELECT peril_no, marine_ref, sum_insured, remarks, gross_amount, contact_email
		FROM qnm.apac_marine_peril WHERE contact_email = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, contactEmail)
	if err != nil {
		return nil, fmt.Errorf("FindApacMarinePerilByContactEmail: %w", err)
	}
	defer rows.Close()
	var out []ApacMarinePeril
	for rows.Next() {
		var r ApacMarinePeril
		if err := rows.Scan(&r.PerilNo, &r.MarineRef, &r.SumInsured, &r.Remarks, &r.GrossAmount, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacMarinePerilWithinLimit3 validates apac marine peril for the nightly close.
func IsApacMarinePerilWithinLimit3(amount float64, ceiling float64) bool {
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

