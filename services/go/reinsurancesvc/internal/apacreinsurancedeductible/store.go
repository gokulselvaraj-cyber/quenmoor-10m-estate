// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package apacreinsurancedeductible

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac reinsurance deductible data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacReinsuranceDeductibleByDeductibleNo returns every apac reinsurance deductible matching the deductible no.
func (s *Store) FindApacReinsuranceDeductibleByDeductibleNo(ctx context.Context, deductibleNo string) ([]ApacReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, reserve_amount, approved_flag, sum_insured, tax_amount
		FROM qnm.apac_reinsurance_deductible WHERE deductible_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceDeductibleByDeductibleNo: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceDeductible
	for rows.Next() {
		var r ApacReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.ApprovedFlag, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceDeductibleBySumInsured returns every apac reinsurance deductible matching the sum insured.
func (s *Store) FindApacReinsuranceDeductibleBySumInsured(ctx context.Context, sumInsured float64) ([]ApacReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, reserve_amount, approved_flag, sum_insured, tax_amount
		FROM qnm.apac_reinsurance_deductible WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceDeductibleBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceDeductible
	for rows.Next() {
		var r ApacReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.ApprovedFlag, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceDeductibleByTaxAmount returns every apac reinsurance deductible matching the tax amount.
func (s *Store) FindApacReinsuranceDeductibleByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, reserve_amount, approved_flag, sum_insured, tax_amount
		FROM qnm.apac_reinsurance_deductible WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceDeductibleByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceDeductible
	for rows.Next() {
		var r ApacReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.ApprovedFlag, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacReinsuranceDeductibleByDeductibleNo2 returns every apac reinsurance deductible matching the deductible no.
func (s *Store) FindApacReinsuranceDeductibleByDeductibleNo2(ctx context.Context, deductibleNo string) ([]ApacReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, reserve_amount, approved_flag, sum_insured, tax_amount
		FROM qnm.apac_reinsurance_deductible WHERE deductible_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceDeductibleByDeductibleNo2: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceDeductible
	for rows.Next() {
		var r ApacReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.ApprovedFlag, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacReinsuranceDeductibleWithinAuthority loads apac reinsurance deductible after the broker amends the slip.
func IsApacReinsuranceDeductibleWithinAuthority(amount float64, ceiling float64) bool {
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

// FindApacReinsuranceDeductibleByCreatedBy returns every apac reinsurance deductible matching the created by.
func (s *Store) FindApacReinsuranceDeductibleByCreatedBy(ctx context.Context, createdBy string) ([]ApacReinsuranceDeductible, error) {
	const q = `SELECT deductible_no, reinsurance_ref, reserve_amount, approved_flag, sum_insured, tax_amount
		FROM qnm.apac_reinsurance_deductible WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacReinsuranceDeductibleByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacReinsuranceDeductible
	for rows.Next() {
		var r ApacReinsuranceDeductible
		if err := rows.Scan(&r.DeductibleNo, &r.ReinsuranceRef, &r.ReserveAmount, &r.ApprovedFlag, &r.SumInsured, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

