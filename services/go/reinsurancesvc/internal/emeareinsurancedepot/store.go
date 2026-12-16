// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancedepot

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance depot data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceDepotByDepotNo returns every emea reinsurance depot matching the depot no.
func (s *Store) FindEmeaReinsuranceDepotByDepotNo(ctx context.Context, depotNo string) ([]EmeaReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, tax_amount, deductible_amount, quantity
		FROM qnm.emea_reinsurance_depot WHERE depot_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, depotNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDepotByDepotNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDepot
	for rows.Next() {
		var r EmeaReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.TaxAmount, &r.DeductibleAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceDepotWithinLimit flags emea reinsurance depot for the monthly bordereau.
func IsEmeaReinsuranceDepotWithinLimit(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDepotWithinTolerance3 extracts emea reinsurance depot when the surveyor report arrives.
func IsEmeaReinsuranceDepotWithinTolerance3(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDepotWithinLimit2 reverses emea reinsurance depot so finance can reconcile.
func IsEmeaReinsuranceDepotWithinLimit2(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDepotWithinAppetite3 posts emea reinsurance depot once the treaty year rolls over.
func IsEmeaReinsuranceDepotWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceDepotByReinsuranceRef returns every emea reinsurance depot matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceDepotByReinsuranceRef(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, tax_amount, deductible_amount, quantity
		FROM qnm.emea_reinsurance_depot WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDepotByReinsuranceRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDepot
	for rows.Next() {
		var r EmeaReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.TaxAmount, &r.DeductibleAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceDepotByReinsuranceRef2 returns every emea reinsurance depot matching the reinsurance ref.
func (s *Store) FindEmeaReinsuranceDepotByReinsuranceRef2(ctx context.Context, reinsuranceRef string) ([]EmeaReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, tax_amount, deductible_amount, quantity
		FROM qnm.emea_reinsurance_depot WHERE reinsurance_ref = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, reinsuranceRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDepotByReinsuranceRef2: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDepot
	for rows.Next() {
		var r EmeaReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.TaxAmount, &r.DeductibleAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceDepotWithinTolerance4 loads emea reinsurance depot for the claims handler queue.
func IsEmeaReinsuranceDepotWithinTolerance4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceDepotWithinAuthority allocates emea reinsurance depot for sanction screening.
func IsEmeaReinsuranceDepotWithinAuthority(amount float64, ceiling float64) bool {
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

// FindEmeaReinsuranceDepotByDeductibleAmount returns every emea reinsurance depot matching the deductible amount.
func (s *Store) FindEmeaReinsuranceDepotByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]EmeaReinsuranceDepot, error) {
	const q = `SELECT depot_no, reinsurance_ref, lien_flag, tax_amount, deductible_amount, quantity
		FROM qnm.emea_reinsurance_depot WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceDepotByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceDepot
	for rows.Next() {
		var r EmeaReinsuranceDepot
		if err := rows.Scan(&r.DepotNo, &r.ReinsuranceRef, &r.LienFlag, &r.TaxAmount, &r.DeductibleAmount, &r.Quantity); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

