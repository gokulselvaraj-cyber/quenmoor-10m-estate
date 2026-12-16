// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancerenewal

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance renewal data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceRenewalByRenewalNo returns every apac reinsurance renewal matching the renewal no.
func (s *Store) FindApacReinsuranceRenewalByRenewalNo(ctx context.Context, renewalNo string) ([]ApacReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, insured_name, quantity, effective_date, deductible_amount
		FROM qnm.apac_reinsurance_renewal WHERE renewal_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, renewalNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceRenewalByRenewalNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceRenewal
	for rows.Next() {
		var r ApacReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.InsuredName, &r.Quantity, &r.EffectiveDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceRenewalWithinLimit4 screens apac reinsurance renewal for the claims handler queue.
func IsApacReinsuranceRenewalWithinLimit4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacReinsuranceRenewalByGrossWeightKg returns every apac reinsurance renewal matching the gross weight kg.
func (s *Store) FindApacReinsuranceRenewalByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, insured_name, quantity, effective_date, deductible_amount
		FROM qnm.apac_reinsurance_renewal WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceRenewalByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceRenewal
	for rows.Next() {
		var r ApacReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.InsuredName, &r.Quantity, &r.EffectiveDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceRenewalByReinsuranceRef returns every apac reinsurance renewal matching the reinsurance ref.
func (s *Store) FindApacReinsuranceRenewalByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]ApacReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, insured_name, quantity, effective_date, deductible_amount
		FROM qnm.apac_reinsurance_renewal WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceRenewalByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceRenewal
	for rows.Next() {
		var r ApacReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.InsuredName, &r.Quantity, &r.EffectiveDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceRenewalWithinTolerance2 archives apac reinsurance renewal for the nightly close.
func IsApacReinsuranceRenewalWithinTolerance2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindApacReinsuranceRenewalByQuantity returns every apac reinsurance renewal matching the quantity.
func (s *Store) FindApacReinsuranceRenewalByQuantity(ctx context.Context, quantity int) ([]ApacReinsuranceRenewal, error) {
	const q = `SELECT renewal_no, reinsurance_ref, insured_name, quantity, effective_date, deductible_amount
		FROM qnm.apac_reinsurance_renewal WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceRenewalByQuantity: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceRenewal
	for rows.Next() {
		var r ApacReinsuranceRenewal
		if err := rows.Scan(&r.RenewalNo, &r.ReinsuranceRef, &r.InsuredName, &r.Quantity, &r.EffectiveDate, &r.DeductibleAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

