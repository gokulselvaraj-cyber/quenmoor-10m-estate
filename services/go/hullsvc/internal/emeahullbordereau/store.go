// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullbordereau

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads emea hull bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullBordereauByBordereauNo returns every emea hull bordereau matching the bordereau no.
func (s *Store) FindEmeaHullBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaHullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, cancelled_flag, expiry_date, sum_insured, vessel_name
		FROM qnm.emea_hull_bordereau WHERE bordereau_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullBordereau
	for rows.Next() {
		var r EmeaHullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.CancelledFlag, &r.ExpiryDate, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullBordereauByEffectiveDate returns every emea hull bordereau matching the effective date.
func (s *Store) FindEmeaHullBordereauByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaHullBordereau, error) {
	const q = `SELECT bordereau_no, hull_ref, cancelled_flag, expiry_date, sum_insured, vessel_name
		FROM qnm.emea_hull_bordereau WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullBordereauByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullBordereau
	for rows.Next() {
		var r EmeaHullBordereau
		if err := rows.Scan(&r.BordereauNo, &r.HullRef, &r.CancelledFlag, &r.ExpiryDate, &r.SumInsured, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

