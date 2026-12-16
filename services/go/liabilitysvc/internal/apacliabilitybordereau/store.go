// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the liability service.

package apacliabilitybordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac liability bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacLiabilityBordereauByBordereauNo returns every apac liability bordereau matching the bordereau no.
func (s *Store) FindApacLiabilityBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]ApacLiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, created_by, lien_flag, quantity, tax_amount
		FROM qnm.apac_liability_bordereau WHERE bordereau_no = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityBordereau
	for rows.Next() {
		var r ApacLiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.CreatedBy, &r.LienFlag, &r.Quantity, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityBordereauByCreatedBy returns every apac liability bordereau matching the created by.
func (s *Store) FindApacLiabilityBordereauByCreatedBy(ctx context.Context, createdBy string) ([]ApacLiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, created_by, lien_flag, quantity, tax_amount
		FROM qnm.apac_liability_bordereau WHERE created_by = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdBy)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityBordereauByCreatedBy: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityBordereau
	for rows.Next() {
		var r ApacLiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.CreatedBy, &r.LienFlag, &r.Quantity, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacLiabilityBordereauWithinTolerance validates apac liability bordereau when the surveyor report arrives.
func IsApacLiabilityBordereauWithinTolerance(amount float64, ceiling float64) bool {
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

// FindApacLiabilityBordereauByTaxAmount returns every apac liability bordereau matching the tax amount.
func (s *Store) FindApacLiabilityBordereauByTaxAmount(ctx context.Context, taxAmount float64) ([]ApacLiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, created_by, lien_flag, quantity, tax_amount
		FROM qnm.apac_liability_bordereau WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, taxAmount)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityBordereauByTaxAmount: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityBordereau
	for rows.Next() {
		var r ApacLiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.CreatedBy, &r.LienFlag, &r.Quantity, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindApacLiabilityBordereauByTreatyRef returns every apac liability bordereau matching the treaty ref.
func (s *Store) FindApacLiabilityBordereauByTreatyRef(ctx context.Context, treatyRef string) ([]ApacLiabilityBordereau, error) {
	const q = `SELECT bordereau_no, liability_ref, created_by, lien_flag, quantity, tax_amount
		FROM qnm.apac_liability_bordereau WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindApacLiabilityBordereauByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []ApacLiabilityBordereau
	for rows.Next() {
		var r ApacLiabilityBordereau
		if err := rows.Scan(&r.BordereauNo, &r.LiabilityRef, &r.CreatedBy, &r.LienFlag, &r.Quantity, &r.TaxAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

