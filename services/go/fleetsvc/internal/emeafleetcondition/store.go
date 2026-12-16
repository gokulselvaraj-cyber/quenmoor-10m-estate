// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package emeafleetcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea fleet condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaFleetConditionByConditionNo returns every emea fleet condition matching the condition no.
func (s *Store) FindEmeaFleetConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaFleetCondition, error) {
	const q = `SELECT condition_no, fleet_ref, gross_amount, remarks, deductible_amount, effective_date
		FROM qnm.emea_fleet_condition WHERE condition_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCondition
	for rows.Next() {
		var r EmeaFleetCondition
		if err := rows.Scan(&r.ConditionNo, &r.FleetRef, &r.GrossAmount, &r.Remarks, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetConditionByEffectiveDate returns every emea fleet condition matching the effective date.
func (s *Store) FindEmeaFleetConditionByEffectiveDate(ctx context.Context, effectiveDate time.Time) ([]EmeaFleetCondition, error) {
	const q = `SELECT condition_no, fleet_ref, gross_amount, remarks, deductible_amount, effective_date
		FROM qnm.emea_fleet_condition WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetConditionByEffectiveDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCondition
	for rows.Next() {
		var r EmeaFleetCondition
		if err := rows.Scan(&r.ConditionNo, &r.FleetRef, &r.GrossAmount, &r.Remarks, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaFleetConditionByExpiryDate returns every emea fleet condition matching the expiry date.
func (s *Store) FindEmeaFleetConditionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaFleetCondition, error) {
	const q = `SELECT condition_no, fleet_ref, gross_amount, remarks, deductible_amount, effective_date
		FROM qnm.emea_fleet_condition WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetConditionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCondition
	for rows.Next() {
		var r EmeaFleetCondition
		if err := rows.Scan(&r.ConditionNo, &r.FleetRef, &r.GrossAmount, &r.Remarks, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaFleetConditionWithinLimit4 recalculates emea fleet condition when the vessel changes flag.
func IsEmeaFleetConditionWithinLimit4(amount float64, ceiling float64) bool {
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

// FindEmeaFleetConditionByEffectiveDate2 returns every emea fleet condition matching the effective date.
func (s *Store) FindEmeaFleetConditionByEffectiveDate2(ctx context.Context, effectiveDate time.Time) ([]EmeaFleetCondition, error) {
	const q = `SELECT condition_no, fleet_ref, gross_amount, remarks, deductible_amount, effective_date
		FROM qnm.emea_fleet_condition WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, effectiveDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaFleetConditionByEffectiveDate2: %w", err)
	}
	defer rows.Close()
	var out []EmeaFleetCondition
	for rows.Next() {
		var r EmeaFleetCondition
		if err := rows.Scan(&r.ConditionNo, &r.FleetRef, &r.GrossAmount, &r.Remarks, &r.DeductibleAmount, &r.EffectiveDate); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

