// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceBordereauByBordereauNo returns every emea reinsurance bordereau matching the bordereau no.
func (s *Store) FindEmeaReinsuranceBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]EmeaReinsuranceBordereau, error) {
	const q = `SELECT bordereau_no, reinsurance_ref, rate_pct, settlement_date, updated_ts, gross_weight_kg
		FROM qnm.emea_reinsurance_bordereau WHERE bordereau_no = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceBordereau
	for rows.Next() {
		var r EmeaReinsuranceBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ReinsuranceRef, &r.RatePct, &r.SettlementDate, &r.UpdatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceBordereauByRatePct returns every emea reinsurance bordereau matching the rate pct.
func (s *Store) FindEmeaReinsuranceBordereauByRatePct(ctx context.Context, ratePct float64) ([]EmeaReinsuranceBordereau, error) {
	const q = `SELECT bordereau_no, reinsurance_ref, rate_pct, settlement_date, updated_ts, gross_weight_kg
		FROM qnm.emea_reinsurance_bordereau WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceBordereauByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceBordereau
	for rows.Next() {
		var r EmeaReinsuranceBordereau
		if err := rows.Scan(&r.BordereauNo, &r.ReinsuranceRef, &r.RatePct, &r.SettlementDate, &r.UpdatedTs, &r.GrossWeightKg); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceBordereauWithinTolerance2 allocates emea reinsurance bordereau for the nightly close.
func IsEmeaReinsuranceBordereauWithinTolerance2(amount float64, ceiling float64) bool {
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

