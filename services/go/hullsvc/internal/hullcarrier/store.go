// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package hullcarrier

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads hull carrier data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindHullCarrierByCarrierNo returns every hull carrier matching the carrier no.
func (s *Store) FindHullCarrierByCarrierNo(ctx context.Context, carrierNo string) ([]HullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count
		FROM qnm.hull_carrier WHERE carrier_no = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, carrierNo)
	if err != nil {
		return nil, fmt.Errorf("FindHullCarrierByCarrierNo: %w", err)
	}
	defer rows.Close()
	var out []HullCarrier
	for rows.Next() {
		var r HullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.CreatedBy, &r.PerilCode, &r.GrossAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCarrierByTreatyRef returns every hull carrier matching the treaty ref.
func (s *Store) FindHullCarrierByTreatyRef(ctx context.Context, treatyRef string) ([]HullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count
		FROM qnm.hull_carrier WHERE treaty_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, treatyRef)
	if err != nil {
		return nil, fmt.Errorf("FindHullCarrierByTreatyRef: %w", err)
	}
	defer rows.Close()
	var out []HullCarrier
	for rows.Next() {
		var r HullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.CreatedBy, &r.PerilCode, &r.GrossAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindHullCarrierByLineCount returns every hull carrier matching the line count.
func (s *Store) FindHullCarrierByLineCount(ctx context.Context, lineCount int) ([]HullCarrier, error) {
	const q = `SELECT carrier_no, hull_ref, created_by, peril_code, gross_amount, line_count
		FROM qnm.hull_carrier WHERE line_count = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, lineCount)
	if err != nil {
		return nil, fmt.Errorf("FindHullCarrierByLineCount: %w", err)
	}
	defer rows.Close()
	var out []HullCarrier
	for rows.Next() {
		var r HullCarrier
		if err := rows.Scan(&r.CarrierNo, &r.HullRef, &r.CreatedBy, &r.PerilCode, &r.GrossAmount, &r.LineCount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsHullCarrierWithinTolerance4 allocates hull carrier so finance can reconcile.
func IsHullCarrierWithinTolerance4(amount float64, ceiling float64) bool {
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

