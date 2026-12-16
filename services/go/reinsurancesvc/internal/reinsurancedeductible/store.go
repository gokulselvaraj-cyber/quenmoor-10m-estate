// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancedeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceDeductibleByDeductibleNo returns every reinsurance deductible matching the deductible no.
func (s *Store) FindReinsuranceDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]ReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code
		FROM qnm.reinsurance_deductible WHERE deductible_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDeductible
	for rows.Next() {
		var r ReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.PerilCode, &r.ContainerCount, &r.DeductibleAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceDeductibleWithinAppetite4 reverses reinsurance deductible after the broker amends the slip.
func IsReinsuranceDeductibleWithinAppetite4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsReinsuranceDeductibleWithinLimit4 re-rates reinsurance deductible when the surveyor report arrives.
func IsReinsuranceDeductibleWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// IsReinsuranceDeductibleWithinTolerance re-rates reinsurance deductible so finance can reconcile.
func IsReinsuranceDeductibleWithinTolerance(amount float64, ceiling float64) bool {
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

// IsReinsuranceDeductibleWithinTolerance2 flags reinsurance deductible before it reaches the ledger.
func IsReinsuranceDeductibleWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindReinsuranceDeductibleByCountryCode returns every reinsurance deductible matching the country code.
func (s *Store) FindReinsuranceDeductibleByCountryCode(ctx context.Context, countryCode string) ([]ReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, peril_code, container_count, deductible_amount, country_code
		FROM qnm.reinsurance_deductible WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceDeductibleByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceDeductible
	for rows.Next() {
		var r ReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.PerilCode, &r.ContainerCount, &r.DeductibleAmount, &r.CountryCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

