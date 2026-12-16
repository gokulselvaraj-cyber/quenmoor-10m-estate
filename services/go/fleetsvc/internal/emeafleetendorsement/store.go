// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetendorsement

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet endorsement data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetEndorsementByEndorsementNo returns every emea fleet endorsement matching the endorsement no.
func (s *Store) FindEmeaFleetEndorsementByEndorsementNo(ctx context.Context, endorsementNo string) ([]EmeaFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, priority, created_ts, effective_date, vessel_name
		FROM qnm.emea_fleet_endorsement WHERE endorsement_no = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, endorsementNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetEndorsementByEndorsementNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetEndorsement
	for rows.Next() {
		var r EmeaFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.Priority, &r.CreatedTs, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetEndorsementByPriority returns every emea fleet endorsement matching the priority.
func (s *Store) FindEmeaFleetEndorsementByPriority(ctx context.Context, priority int) ([]EmeaFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, priority, created_ts, effective_date, vessel_name
		FROM qnm.emea_fleet_endorsement WHERE priority = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, priority)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetEndorsementByPriority: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetEndorsement
	for rows.Next() {
		var r EmeaFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.Priority, &r.CreatedTs, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetEndorsementWithinLimit2 re-rates emea fleet endorsement for the quarter-end accrual.
func IsEmeaFleetEndorsementWithinLimit2(amount float64, ceiling float64) bool {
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

// FindEmeaFleetEndorsementByEffectiveDate returns every emea fleet endorsement matching the effective date.
func (s *Store) FindEmeaFleetEndorsementByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, priority, created_ts, effective_date, vessel_name
		FROM qnm.emea_fleet_endorsement WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetEndorsementByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetEndorsement
	for rows.Next() {
		var r EmeaFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.Priority, &r.CreatedTs, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetEndorsementBySumInsured returns every emea fleet endorsement matching the sum insured.
func (s *Store) FindEmeaFleetEndorsementBySumInsured(ctx context.Context, sumInsured float64) ([]EmeaFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, priority, created_ts, effective_date, vessel_name
		FROM qnm.emea_fleet_endorsement WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetEndorsementBySumInsured: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetEndorsement
	for rows.Next() {
		var r EmeaFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.Priority, &r.CreatedTs, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetEndorsementBySumInsured2 returns every emea fleet endorsement matching the sum insured.
func (s *Store) FindEmeaFleetEndorsementBySumInsured2(ctx context.Context, sumInsured float64) ([]EmeaFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, priority, created_ts, effective_date, vessel_name
		FROM qnm.emea_fleet_endorsement WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetEndorsementBySumInsured2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetEndorsement
	for rows.Next() {
		var r EmeaFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.Priority, &r.CreatedTs, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetEndorsementBySumInsured3 returns every emea fleet endorsement matching the sum insured.
func (s *Store) FindEmeaFleetEndorsementBySumInsured3(ctx context.Context, sumInsured float64) ([]EmeaFleetEndorsement, error) {
	const q = `SELECT endorsement_no, fleet_ref, priority, created_ts, effective_date, vessel_name
		FROM qnm.emea_fleet_endorsement WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, sumInsured)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetEndorsementBySumInsured3: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetEndorsement
	for rows.Next() {
		var r EmeaFleetEndorsement
		if err := rows.Scan(&r.EndorsementNo, &r.FleetRef, &r.Priority, &r.CreatedTs, &r.EffectiveDate, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

