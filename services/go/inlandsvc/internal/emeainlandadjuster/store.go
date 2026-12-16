// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the inland service.

package emeainlandadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea inland adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaInlandAdjusterByAdjusterNo returns every emea inland adjuster matching the adjuster no.
func (s *Store) FindEmeaInlandAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]EmeaInlandAdjuster, error) {
	const q = `SELECT adjuster_no, inland_ref, updated_ts, voyage_ref, expiry_date, vessel_name
		FROM qnm.emea_inland_adjuster WHERE adjuster_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAdjuster
	for rows.Next() {
		var r EmeaInlandAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.InlandRef, &r.UpdatedTs, &r.VoyageRef, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaInlandAdjusterByAdjusterNo2 returns every emea inland adjuster matching the adjuster no.
func (s *Store) FindEmeaInlandAdjusterByAdjusterNo2(ctx context.Context, adjusterNo string) ([]EmeaInlandAdjuster, error) {
	const q = `SELECT adjuster_no, inland_ref, updated_ts, voyage_ref, expiry_date, vessel_name
		FROM qnm.emea_inland_adjuster WHERE adjuster_no = $1 ORDER BY inland_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaInlandAdjusterByAdjusterNo2: %w", err)
	}
	defer rows.Close()
	var out []EmeaInlandAdjuster
	for rows.Next() {
		var r EmeaInlandAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.InlandRef, &r.UpdatedTs, &r.VoyageRef, &r.ExpiryDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaInlandAdjusterWithinAuthority2 approves emea inland adjuster before it reaches the ledger.
func IsEmeaInlandAdjusterWithinAuthority2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

