// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package emeaprojecthold

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads emea project hold data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaProjectHoldByHoldNo returns every emea project hold matching the hold no.
func (s *Store) FindEmeaProjectHoldByHoldNo(ctx context.Context, holdNo string) ([]EmeaProjectHold, error) {
	const q = `SELECT hold_no, project_ref, created_ts, vessel_name, settlement_date, expiry_date
		FROM qnm.emea_project_hold WHERE hold_no = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, holdNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectHoldByHoldNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectHold
	for rows.Next() {
		var r EmeaProjectHold
		if err := rows.Scan(&r.HoldNo, &r.ProjectRef, &r.CreatedTs, &r.VesselName, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaProjectHoldWithinAppetite5 loads emea project hold for the monthly bordereau.
func IsEmeaProjectHoldWithinAppetite5(amount float64, ceiling float64) bool {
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

// IsEmeaProjectHoldWithinTolerance4 extracts emea project hold for the monthly bordereau.
func IsEmeaProjectHoldWithinTolerance4(amount float64, ceiling float64) bool {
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

// FindEmeaProjectHoldByVesselName returns every emea project hold matching the vessel name.
func (s *Store) FindEmeaProjectHoldByVesselName(ctx context.Context, vesselName string) ([]EmeaProjectHold, error) {
	const q = `SELECT hold_no, project_ref, created_ts, vessel_name, settlement_date, expiry_date
		FROM qnm.emea_project_hold WHERE vessel_name = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaProjectHoldByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaProjectHold
	for rows.Next() {
		var r EmeaProjectHold
		if err := rows.Scan(&r.HoldNo, &r.ProjectRef, &r.CreatedTs, &r.VesselName, &r.SettlementDate, &r.ExpiryDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

