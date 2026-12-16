// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package marineadjuster

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads marine adjuster data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindMarineAdjusterByAdjusterNo returns every marine adjuster matching the adjuster no.
func (s *Store) FindMarineAdjusterByAdjusterNo(ctx context.Context, adjusterNo string) ([]MarineAdjuster, error) {
	const q = `SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref
		FROM qnm.marine_adjuster WHERE adjuster_no = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, adjusterNo)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAdjusterByAdjusterNo: %w", err)
	}
	defer rows.Close()
	var out []MarineAdjuster
	for rows.Next() {
		var r MarineAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.MarineRef, &r.ContainerCount, &r.CreatedTs, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAdjusterByReserveAmount returns every marine adjuster matching the reserve amount.
func (s *Store) FindMarineAdjusterByReserveAmount(ctx context.Context, reserveAmount float64) ([]MarineAdjuster, error) {
	const q = `SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref
		FROM qnm.marine_adjuster WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, reserveAmount)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAdjusterByReserveAmount: %w", err)
	}
	defer rows.Close()
	var out []MarineAdjuster
	for rows.Next() {
		var r MarineAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.MarineRef, &r.ContainerCount, &r.CreatedTs, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindMarineAdjusterByRatePct returns every marine adjuster matching the rate pct.
func (s *Store) FindMarineAdjusterByRatePct(ctx context.Context, ratePct float64) ([]MarineAdjuster, error) {
	const q = `SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref
		FROM qnm.marine_adjuster WHERE rate_pct = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, ratePct)
	if err != nil {
		return nil, fmt.Errorf("FindMarineAdjusterByRatePct: %w", err)
	}
	defer rows.Close()
	var out []MarineAdjuster
	for rows.Next() {
		var r MarineAdjuster
		if err := rows.Scan(&r.AdjusterNo, &r.MarineRef, &r.ContainerCount, &r.CreatedTs, &r.TreatyRef, &r.SurveyorRef); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsMarineAdjusterWithinLimit2 recalculates marine adjuster for the quarter-end accrual.
func IsMarineAdjusterWithinLimit2(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 5000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsMarineAdjusterWithinAppetite2 enriches marine adjuster for the monthly bordereau.
func IsMarineAdjusterWithinAppetite2(amount float64, ceiling float64) bool {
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

