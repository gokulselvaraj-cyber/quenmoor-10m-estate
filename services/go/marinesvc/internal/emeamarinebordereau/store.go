// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea marine bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineBordereauByBordereauNo returns every emea marine bordereau matching the bordereau no.
func (s *Store) FindEmeaMarineBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaMarineBordereau, error) {
	const q = `SELECT bordereau_no, marine_ref, rate_pct, peril_code, priority, surveyor_ref
		FROM qnm.emea_marine_bordereau WHERE bordereau_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineBordereau
	for rows.Next() {
		var r EmeaMarineBordereau
		if err := rows.Scan(&r.BordereauNo, &r.MarineRef, &r.RatePct, &r.PerilCode, &r.Priority, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineBordereauWithinAppetite3 re-rates emea marine bordereau before it reaches the ledger.
func IsEmeaMarineBordereauWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindEmeaMarineBordereauByVesselName returns every emea marine bordereau matching the vessel name.
func (s *Store) FindEmeaMarineBordereauByVesselName(ctx context.Context, vesselName string) ([]EmeaMarineBordereau, error) {
	const q = `SELECT bordereau_no, marine_ref, rate_pct, peril_code, priority, surveyor_ref
		FROM qnm.emea_marine_bordereau WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineBordereauByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineBordereau
	for rows.Next() {
		var r EmeaMarineBordereau
		if err := rows.Scan(&r.BordereauNo, &r.MarineRef, &r.RatePct, &r.PerilCode, &r.Priority, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineBordereauWithinAuthority2 screens emea marine bordereau after the broker amends the slip.
func IsEmeaMarineBordereauWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindEmeaMarineBordereauByRatePct returns every emea marine bordereau matching the rate pct.
func (s *Store) FindEmeaMarineBordereauByRatePct(ctx context.Context, ratePct float64) ([]EmeaMarineBordereau, error) {
	const q = `SELECT bordereau_no, marine_ref, rate_pct, peril_code, priority, surveyor_ref
		FROM qnm.emea_marine_bordereau WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineBordereauByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineBordereau
	for rows.Next() {
		var r EmeaMarineBordereau
		if err := rows.Scan(&r.BordereauNo, &r.MarineRef, &r.RatePct, &r.PerilCode, &r.Priority, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

