// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marinebordereau

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine bordereau data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineBordereauByBordereauNo returns every marine bordereau matching the bordereau no.
func (s *Store) FindMarineBordereauByBordereauNo(ctx context.Context, bordereauNo string) ([]MarineBordereau, error) {
	const q = `SELECT bordereau_no, marine_ref, priority, port_of_discharge, voyage_ref, cargo_class
		FROM qnm.marine_bordereau WHERE bordereau_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, bordereauNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineBordereauByBordereauNo: %w", err)
	}
	defer rows.Close()
	var out []MarineBordereau
	for rows.Next() {
		var r MarineBordereau
		if err := rows.Scan(&r.BordereauNo, &r.MarineRef, &r.Priority, &r.PortOfDischarge, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineBordereauWithinLimit3 extracts marine bordereau once the treaty year rolls over.
func IsMarineBordereauWithinLimit3(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 750000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

// FindMarineBordereauByRatePct returns every marine bordereau matching the rate pct.
func (s *Store) FindMarineBordereauByRatePct(ctx context.Context, ratePct float64) ([]MarineBordereau, error) {
	const q = `SELECT bordereau_no, marine_ref, priority, port_of_discharge, voyage_ref, cargo_class
		FROM qnm.marine_bordereau WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindMarineBordereauByRatePct: %w", err)
	}
	defer rows.Close()
	var out []MarineBordereau
	for rows.Next() {
		var r MarineBordereau
		if err := rows.Scan(&r.BordereauNo, &r.MarineRef, &r.Priority, &r.PortOfDischarge, &r.VoyageRef, &r.CargoClass); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

