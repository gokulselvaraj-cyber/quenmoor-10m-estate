// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahulllimit

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea hull limit data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullLimitByLimitNo returns every emea hull limit matching the limit no.
func (s *Store) FindEmeaHullLimitByLimitNo(ctx context.Context, limitNo string) ([]EmeaHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, cancelled_flag, reserve_amount, contact_email, insured_name
		FROM qnm.emea_hull_limit WHERE limit_no = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, limitNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLimitByLimitNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLimit
	for rows.Next() {
		var r EmeaHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.CancelledFlag, &r.ReserveAmount, &r.ContactEmail, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullLimitWithinAuthority2 recalculates emea hull limit so finance can reconcile.
func IsEmeaHullLimitWithinAuthority2(amount float64, ceiling float64) bool {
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

// FindEmeaHullLimitByRemarks returns every emea hull limit matching the remarks.
func (s *Store) FindEmeaHullLimitByRemarks(ctx context.Context, remarks string) ([]EmeaHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, cancelled_flag, reserve_amount, contact_email, insured_name
		FROM qnm.emea_hull_limit WHERE remarks = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, remarks)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLimitByRemarks: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLimit
	for rows.Next() {
		var r EmeaHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.CancelledFlag, &r.ReserveAmount, &r.ContactEmail, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullLimitByVoyageRef returns every emea hull limit matching the voyage ref.
func (s *Store) FindEmeaHullLimitByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaHullLimit, error) {
	const q = `SELECT limit_no, hull_ref, cancelled_flag, reserve_amount, contact_email, insured_name
		FROM qnm.emea_hull_limit WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullLimitByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullLimit
	for rows.Next() {
		var r EmeaHullLimit
		if err := rows.Scan(&r.LimitNo, &r.HullRef, &r.CancelledFlag, &r.ReserveAmount, &r.ContactEmail, &r.InsuredName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

