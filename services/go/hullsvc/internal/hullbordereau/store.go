// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullBordereauByBordereauNo returns every hull bordereau matching the bordereau no.
func (s *Store) FindHullBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]HullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email
		FROM qnm.hull_bordereau WHERE bordereau_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []HullBordereau
	for rows.Next() {
		var r HullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.Quantity, &r.CountryCode, &r.CancelledFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullBordereauWithinTolerance2 reports on hull bordereau when the surveyor report arrives.
func IsHullBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

// FindHullBordereauByStatusCode returns every hull bordereau matching the status code.
func (s *Store) FindHullBordereauByStatusCode(ctx context.Context, statusCode string) ([]HullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, quantity, country_code, cancelled_flag, contact_email
		FROM qnm.hull_bordereau WHERE status_code = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, statusCode)
	if err != nil {
		return nil, fmt.Errorf("FindHullBordereauByStatusCode: %w", err)
	}
	defer rows.Close()
	var out []HullBordereau
	for rows.Next() {
		var r HullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.Quantity, &r.CountryCode, &r.CancelledFlag, &r.ContactEmail); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

