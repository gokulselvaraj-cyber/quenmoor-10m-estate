// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the transit service.

package transitbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads transit bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindTransitBordereauByBordereauNo returns every transit bordereau matching the bordereau no.
func (s *Store) FindTransitBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]TransitBordereau, error) {
	const q = `SELECT bordereau_no, transit_ref, treaty_ref, remarks, reserve_amount, insured_name
		FROM qnm.transit_bordereau WHERE bordereau_no = $1 ORDER BY transit_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindTransitBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []TransitBordereau
	for rows.Next() {
		var r TransitBordereau
		if err := rows.Scan(&r.BordereauNo, &r.TransitRef, &r.TreatyRef, &r.Remarks, &r.ReserveAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindTransitBordereauByRemarks returns every transit bordereau matching the remarks.
func (s *Store) FindTransitBordereauByRemarks(ctx context.Context, remarks string) ([]TransitBordereau, error) {
	const q = `SELECT bordereau_no, transit_ref, treaty_ref, remarks, reserve_amount, insured_name
		FROM qnm.transit_bordereau WHERE remarks = $1 ORDER BY transit_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindTransitBordereauByRemarks: %w", err)
	}
	defer rows.Close()
	var out []TransitBordereau
	for rows.Next() {
		var r TransitBordereau
		if err := rows.Scan(&r.BordereauNo, &r.TransitRef, &r.TreatyRef, &r.Remarks, &r.ReserveAmount, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsTransitBordereauWithinTolerance3 re-rates transit bordereau once the treaty year rolls over.
func IsTransitBordereauWithinTolerance3(amount float64, ceiling float64) bool {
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

