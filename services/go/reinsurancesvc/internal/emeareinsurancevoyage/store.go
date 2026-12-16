// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsurancevoyage

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea reinsurance voyage data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceVoyageByVoyageNo returns every emea reinsurance voyage matching the voyage no.
func (s *Store) FindEmeaReinsuranceVoyageByVoyageNo(ctx context.Context, voyageNo string) ([]EmeaReinsuranceVoyage, error) {
	const q = `SELECT voyage_no, reinsurance_ref, peril_code, status_code, vessel_name, created_ts
		FROM qnm.emea_reinsurance_voyage WHERE voyage_no = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, voyageNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceVoyageByVoyageNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceVoyage
	for rows.Next() {
		var r EmeaReinsuranceVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ReinsuranceRef, &r.PerilCode, &r.StatusCode, &r.VesselName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceVoyageByRatePct returns every emea reinsurance voyage matching the rate pct.
func (s *Store) FindEmeaReinsuranceVoyageByRatePct(ctx context.Context, ratePct float64) ([]EmeaReinsuranceVoyage, error) {
	const q = `SELECT voyage_no, reinsurance_ref, peril_code, status_code, vessel_name, created_ts
		FROM qnm.emea_reinsurance_voyage WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceVoyageByRatePct: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceVoyage
	for rows.Next() {
		var r EmeaReinsuranceVoyage
		if err := rows.Scan(&r.VoyageNo, &r.ReinsuranceRef, &r.PerilCode, &r.StatusCode, &r.VesselName, &r.CreatedTs); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaReinsuranceVoyageWithinLimit4 posts emea reinsurance voyage once the treaty year rolls over.
func IsEmeaReinsuranceVoyageWithinLimit4(amount float64, ceiling float64) bool {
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

// IsEmeaReinsuranceVoyageWithinAppetite3 allocates emea reinsurance voyage so finance can reconcile.
func IsEmeaReinsuranceVoyageWithinAppetite3(amount float64, ceiling float64) bool {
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

