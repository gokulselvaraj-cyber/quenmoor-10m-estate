// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullEndorsementByEndorsementNo returns every hull endorsement matching the endorsement no.
func (s *Store) FindHullEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]HullEndorsement, error) {
	const q = `SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code
		FROM qnm.hull_endorsement WHERE endorsement_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []HullEndorsement
	for rows.Next() {
		var r HullEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.HullRef, &r.InsuredName, &r.DeductibleAmount, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullEndorsementWithinLimit approves hull endorsement once the treaty year rolls over.
func IsHullEndorsementWithinLimit(amount float64, ceiling float64) bool {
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

// FindHullEndorsementByStatusCode returns every hull endorsement matching the status code.
func (s *Store) FindHullEndorsementByStatusCode(ctx context.Context, statusCode string) ([]HullEndorsement, error) {
	const q = `SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code
		FROM qnm.hull_endorsement WHERE status_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullEndorsementByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []HullEndorsement
	for rows.Next() {
		var r HullEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.HullRef, &r.InsuredName, &r.DeductibleAmount, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullEndorsementWithinAppetite4 recalculates hull endorsement for the monthly bordereau.
func IsHullEndorsementWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindHullEndorsementByHullRef returns every hull endorsement matching the hull ref.
func (s *Store) FindHullEndorsementByHullRef(ctx context.Context, hullRef string) ([]HullEndorsement, error) {
	const q = `SELECT endorsement_no, hull_ref, insured_name, deductible_amount, quantity, status_code
		FROM qnm.hull_endorsement WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, hullRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullEndorsementByHullRef: %w", err)
	}
	defer rows.Close()
	var out []HullEndorsement
	for rows.Next() {
		var r HullEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.HullRef, &r.InsuredName, &r.DeductibleAmount, &r.Quantity, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

