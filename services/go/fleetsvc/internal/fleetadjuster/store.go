// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package fleetadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"time"
)

// Store reads fleet adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindFleetAdjusterByAdjusterNo returns every fleet adjuster matching the adjuster no.
func (s *Store) FindFleetAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]FleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref
		FROM qnm.fleet_adjuster WHERE adjuster_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []FleetAdjuster
	for rows.Next() {
		var r FleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.LienFlag, &r.GrossAmount, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAdjusterByDeductibleAmount returns every fleet adjuster matching the deductible amount.
func (s *Store) FindFleetAdjusterByDeductibleAmount(ctx context.Context, deductibleAmount float64) ([]FleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref
		FROM qnm.fleet_adjuster WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, deductibleAmount)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAdjusterByDeductibleAmount: %w", err)
	}
	defer rows.Close()
	var out []FleetAdjuster
	for rows.Next() {
		var r FleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.LienFlag, &r.GrossAmount, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAdjusterByCreatedTs returns every fleet adjuster matching the created ts.
func (s *Store) FindFleetAdjusterByCreatedTs(ctx context.Context, createdTs time.Time) ([]FleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref
		FROM qnm.fleet_adjuster WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAdjusterByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []FleetAdjuster
	for rows.Next() {
		var r FleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.LienFlag, &r.GrossAmount, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindFleetAdjusterByApprovedFlag returns every fleet adjuster matching the approved flag.
func (s *Store) FindFleetAdjusterByApprovedFlag(ctx context.Context, approvedFlag bool) ([]FleetAdjuster, error) {
	const q = `SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref
		FROM qnm.fleet_adjuster WHERE approved_flag = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, approvedFlag)
	if err != nil {
		return nil, fmt.Errorf("FindFleetAdjusterByApprovedFlag: %w", err)
	}
	defer rows.Close()
	var out []FleetAdjuster
	for rows.Next() {
		var r FleetAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.FleetRef, &r.LienFlag, &r.GrossAmount, &r.ReserveAmount, &r.TreatyRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

