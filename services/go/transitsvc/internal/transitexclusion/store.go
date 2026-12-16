// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitexclusion

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads transit exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitExclusionByExclusionNo returns every transit exclusion matching the exclusion no.
func (s *Store) FindTransitExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]TransitExclusion, error) {
	const q = `SELECT exclusion_no, transit_ref, status_code, quantity, deductible_amount, created_by
		FROM qnm.transit_exclusion WHERE exclusion_no = $1 ORDER BY transit_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []TransitExclusion
	for rows.Next() {
		var r TransitExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.TransitRef, &r.StatusCode, &r.Quantity, &r.DeductibleAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitExclusionByQuantity returns every transit exclusion matching the quantity.
func (s *Store) FindTransitExclusionByQuantity(ctx context.Context, quantity int) ([]TransitExclusion, error) {
	const q = `SELECT exclusion_no, transit_ref, status_code, quantity, deductible_amount, created_by
		FROM qnm.transit_exclusion WHERE quantity = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, quantity)
	if err != nil {
		return nil, fmt.Errorf("FindTransitExclusionByQuantity: %w", err)
	}
	defer rows.Close()
	var out []TransitExclusion
	for rows.Next() {
		var r TransitExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.TransitRef, &r.StatusCode, &r.Quantity, &r.DeductibleAmount, &r.CreatedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

