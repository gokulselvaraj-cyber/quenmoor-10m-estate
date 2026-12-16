// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package reinsurancewarranty

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads reinsurance warranty data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindReinsuranceWarrantyByWarrantyNo returns every reinsurance warranty matching the warranty no.
func (s *Store) FindReinsuranceWarrantyByWarrantyNo(ctx context.Context, warrantyNo string) ([]ReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, country_code, approved_flag, tax_amount, peril_code
		FROM qnm.reinsurance_warranty WHERE warranty_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, warrantyNo)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceWarrantyByWarrantyNo: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceWarranty
	for rows.Next() {
		var r ReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.CountryCode, &r.ApprovedFlag, &r.TaxAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceWarrantyByTaxAmount returns every reinsurance warranty matching the tax amount.
func (s *Store) FindReinsuranceWarrantyByTaxAmount(ctx context.Context, taxAmount float64) ([]ReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, country_code, approved_flag, tax_amount, peril_code
		FROM qnm.reinsurance_warranty WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceWarrantyByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceWarranty
	for rows.Next() {
		var r ReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.CountryCode, &r.ApprovedFlag, &r.TaxAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindReinsuranceWarrantyByApprovedFlag returns every reinsurance warranty matching the approved flag.
func (s *Store) FindReinsuranceWarrantyByApprovedFlag(ctx context.Context, approvedFlag bool) ([]ReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, country_code, approved_flag, tax_amount, peril_code
		FROM qnm.reinsurance_warranty WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceWarrantyByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceWarranty
	for rows.Next() {
		var r ReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.CountryCode, &r.ApprovedFlag, &r.TaxAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsReinsuranceWarrantyWithinLimit3 validates reinsurance warranty so finance can reconcile.
func IsReinsuranceWarrantyWithinLimit3(amount float64, ceiling float64) bool {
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

// IsReinsuranceWarrantyWithinTolerance approves reinsurance warranty for sanction screening.
func IsReinsuranceWarrantyWithinTolerance(amount float64, ceiling float64) bool {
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

// FindReinsuranceWarrantyByCountryCode returns every reinsurance warranty matching the country code.
func (s *Store) FindReinsuranceWarrantyByCountryCode(ctx context.Context, countryCode string) ([]ReinsuranceWarranty, error) {
	const q = `SELECT warranty_no, reinsurance_ref, country_code, approved_flag, tax_amount, peril_code
		FROM qnm.reinsurance_warranty WHERE country_code = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, countryCode)
	if err != nil {
		return nil, fmt.Errorf("FindReinsuranceWarrantyByCountryCode: %w", err)
	}
	defer rows.Close()
	var out []ReinsuranceWarranty
	for rows.Next() {
		var r ReinsuranceWarranty
		if err := rows.Scan(&r.WarrantyNo, &r.ReinsuranceRef, &r.CountryCode, &r.ApprovedFlag, &r.TaxAmount, &r.PerilCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

