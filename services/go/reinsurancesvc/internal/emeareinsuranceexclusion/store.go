// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the reinsurance service.

package emeareinsuranceexclusion

import (
	"context"
	"database/sql"
	"fmt"
)

// Store reads emea reinsurance exclusion data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaReinsuranceExclusionByExclusionNo returns every emea reinsurance exclusion matching the exclusion no.
func (s *Store) FindEmeaReinsuranceExclusionByExclusionNo(ctx context.Context, exclusionNo string) ([]EmeaReinsuranceExclusion, error) {
	const q = `SELECT exclusion_no, reinsurance_ref, voyage_ref, created_ts, deductible_amount, vessel_name
		FROM qnm.emea_reinsurance_exclusion WHERE exclusion_no = $1 ORDER BY reinsurance_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, exclusionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExclusionByExclusionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExclusion
	for rows.Next() {
		var r EmeaReinsuranceExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ReinsuranceRef, &r.VoyageRef, &r.CreatedTs, &r.DeductibleAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaReinsuranceExclusionByCancelledFlag returns every emea reinsurance exclusion matching the cancelled flag.
func (s *Store) FindEmeaReinsuranceExclusionByCancelledFlag(ctx context.Context, cancelledFlag bool) ([]EmeaReinsuranceExclusion, error) {
	const q = `SELECT exclusion_no, reinsurance_ref, voyage_ref, created_ts, deductible_amount, vessel_name
		FROM qnm.emea_reinsurance_exclusion WHERE cancelled_flag = $1 ORDER BY reinsurance_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, cancelledFlag)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaReinsuranceExclusionByCancelledFlag: %w", err)
	}
	defer rows.Close()
	var out []EmeaReinsuranceExclusion
	for rows.Next() {
		var r EmeaReinsuranceExclusion
		if err := rows.Scan(&r.ExclusionNo, &r.ReinsuranceRef, &r.VoyageRef, &r.CreatedTs, &r.DeductibleAmount, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

