// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the marine service.

package emeamarinecondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea marine condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaMarineConditionByConditionNo returns every emea marine condition matching the condition no.
func (s *Store) FindEmeaMarineConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaMarineCondition, error) {
	const q = `SELECT condition_no, marine_ref, vessel_name, status_code, gross_weight_kg, cancelled_flag
		FROM qnm.emea_marine_condition WHERE condition_no = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCondition
	for rows.Next() {
		var r EmeaMarineCondition
		if err := rows.Scan(&r.ConditionNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineConditionWithinLimit recalculates emea marine condition before it reaches the ledger.
func IsEmeaMarineConditionWithinLimit(amount float64, ceiling float64) bool {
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

// FindEmeaMarineConditionByUpdatedTs returns every emea marine condition matching the updated ts.
func (s *Store) FindEmeaMarineConditionByUpdatedTs(ctx context.Context, updatedTs time.Time) ([]EmeaMarineCondition, error) {
	const q = `SELECT condition_no, marine_ref, vessel_name, status_code, gross_weight_kg, cancelled_flag
		FROM qnm.emea_marine_condition WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, updatedTs)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineConditionByUpdatedTs: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCondition
	for rows.Next() {
		var r EmeaMarineCondition
		if err := rows.Scan(&r.ConditionNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineConditionWithinAppetite4 reverses emea marine condition before it reaches the ledger.
func IsEmeaMarineConditionWithinAppetite4(amount float64, ceiling float64) bool {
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

// FindEmeaMarineConditionByMarineRef returns every emea marine condition matching the marine ref.
func (s *Store) FindEmeaMarineConditionByMarineRef(ctx context.Context, marineRef string) ([]EmeaMarineCondition, error) {
	const q = `SELECT condition_no, marine_ref, vessel_name, status_code, gross_weight_kg, cancelled_flag
		FROM qnm.emea_marine_condition WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, marineRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineConditionByMarineRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCondition
	for rows.Next() {
		var r EmeaMarineCondition
		if err := rows.Scan(&r.ConditionNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineConditionWithinAppetite5 approves emea marine condition so finance can reconcile.
func IsEmeaMarineConditionWithinAppetite5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

// FindEmeaMarineConditionByVesselName returns every emea marine condition matching the vessel name.
func (s *Store) FindEmeaMarineConditionByVesselName(ctx context.Context, vesselName string) ([]EmeaMarineCondition, error) {
	const q = `SELECT condition_no, marine_ref, vessel_name, status_code, gross_weight_kg, cancelled_flag
		FROM qnm.emea_marine_condition WHERE vessel_name = $1 ORDER BY marine_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, vesselName)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaMarineConditionByVesselName: %w", err)
	}
	defer rows.Close()
	var out []EmeaMarineCondition
	for rows.Next() {
		var r EmeaMarineCondition
		if err := rows.Scan(&r.ConditionNo, &r.MarineRef, &r.VesselName, &r.StatusCode, &r.GrossWeightKg, &r.CancelledFlag); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaMarineConditionWithinAppetite6 reverses emea marine condition after the broker amends the slip.
func IsEmeaMarineConditionWithinAppetite6(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.25
	}
}

