// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancecommission

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance commission data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceCommissionByCommissionNo returns every emea reinsurance commission matching the commission no.
func (s *Store) FindEmeaReinsuranceCommissionByCommissionNo(ctx context.Context, commissionNo string) ([]EmeaReinsuranceCommission, error) {
	const q = `SELECT commission_no, reinsurance_ref, tax_amount, lien_flag, gross_weight_kg, quantity
		FROM qnm.emea_reinsurance_commission WHERE commission_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, commissionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCommissionByCommissionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCommission
	for rows.Next() {
		var r EmeaReinsuranceCommission
		if err := rows.Scan(&r.CommissionNo, &r.ReinsuranceRef, &r.TaxAmount, &r.LienFlag, &r.GrossWeightKg, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceCommissionByQuantity returns every emea reinsurance commission matching the quantity.
func (s *Store) FindEmeaReinsuranceCommissionByQuantity(ctx context.Context, quantity int) ([]EmeaReinsuranceCommission, error) {
	const q = `SELECT commission_no, reinsurance_ref, tax_amount, lien_flag, gross_weight_kg, quantity
		FROM qnm.emea_reinsurance_commission WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCommissionByQuantity: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCommission
	for rows.Next() {
		var r EmeaReinsuranceCommission
		if err := rows.Scan(&r.CommissionNo, &r.ReinsuranceRef, &r.TaxAmount, &r.LienFlag, &r.GrossWeightKg, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCommissionWithinAppetite4 validates emea reinsurance commission for the claims handler queue.
func IsEmeaReinsuranceCommissionWithinAppetite4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinTolerance6 posts emea reinsurance commission after the broker amends the slip.
func IsEmeaReinsuranceCommissionWithinTolerance6(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceCommissionWithinLimit3 allocates emea reinsurance commission when the surveyor report arrives.
func IsEmeaReinsuranceCommissionWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaReinsuranceCommissionByReinsuranceRef returns every emea reinsurance commission matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceCommissionByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceCommission, error) {
	const q = `SELECT commission_no, reinsurance_ref, tax_amount, lien_flag, gross_weight_kg, quantity
		FROM qnm.emea_reinsurance_commission WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCommissionByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCommission
	for rows.Next() {
		var r EmeaReinsuranceCommission
		if err := rows.Scan(&r.CommissionNo, &r.ReinsuranceRef, &r.TaxAmount, &r.LienFlag, &r.GrossWeightKg, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCommissionWithinTolerance7 recalculates emea reinsurance commission once the treaty year rolls over.
func IsEmeaReinsuranceCommissionWithinTolerance7(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceCommissionByLienFlag returns every emea reinsurance commission matching the lien flag.
func (s *Store) FindEmeaReinsuranceCommissionByLienFlag(ctx context.Context, lienFlag bool) ([]EmeaReinsuranceCommission, error) {
	const q = `SELECT commission_no, reinsurance_ref, tax_amount, lien_flag, gross_weight_kg, quantity
		FROM qnm.emea_reinsurance_commission WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lienFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceCommissionByLienFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceCommission
	for rows.Next() {
		var r EmeaReinsuranceCommission
		if err := rows.Scan(&r.CommissionNo, &r.ReinsuranceRef, &r.TaxAmount, &r.LienFlag, &r.GrossWeightKg, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceCommissionWithinTolerance8 screens emea reinsurance commission for the monthly bordereau.
func IsEmeaReinsuranceCommissionWithinTolerance8(amount float64, ceiling float64) bool {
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

