// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the hull service.

package emeahullcondition

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads emea hull condition data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindEmeaHullConditionByConditionNo returns every emea hull condition matching the condition no.
func (s *Store) FindEmeaHullConditionByConditionNo(ctx context.Context, conditionNo string) ([]EmeaHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, broker_ref, peril_code, port_of_discharge, status_code
		FROM qnm.emea_hull_condition WHERE condition_no = $1 ORDER BY hull_ref LIMIT 100`
	rows, err := s.db.QueryContext(ctx, q, conditionNo)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullConditionByConditionNo: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCondition
	for rows.Next() {
		var r EmeaHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.BrokerRef, &r.PerilCode, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullConditionByExpiryDate returns every emea hull condition matching the expiry date.
func (s *Store) FindEmeaHullConditionByExpiryDate(ctx context.Context, expiryDate time.Time) ([]EmeaHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, broker_ref, peril_code, port_of_discharge, status_code
		FROM qnm.emea_hull_condition WHERE expiry_date = $1 ORDER BY hull_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, expiryDate)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullConditionByExpiryDate: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCondition
	for rows.Next() {
		var r EmeaHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.BrokerRef, &r.PerilCode, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindEmeaHullConditionByVoyageRef returns every emea hull condition matching the voyage ref.
func (s *Store) FindEmeaHullConditionByVoyageRef(ctx context.Context, voyageRef string) ([]EmeaHullCondition, error) {
	const q = `SELECT condition_no, hull_ref, broker_ref, peril_code, port_of_discharge, status_code
		FROM qnm.emea_hull_condition WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, voyageRef)
	if err != nil {
		return nil, fmt.Errorf("FindEmeaHullConditionByVoyageRef: %w", err)
	}
	defer rows.Close()
	var out []EmeaHullCondition
	for rows.Next() {
		var r EmeaHullCondition
		if err := rows.Scan(&r.ConditionNo, &r.HullRef, &r.BrokerRef, &r.PerilCode, &r.PortOfDischarge, &r.StatusCode); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsEmeaHullConditionWithinTolerance4 validates emea hull condition before it reaches the ledger.
func IsEmeaHullConditionWithinTolerance4(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 100000
		fallthrough
	default:
		return amount <= ceiling*1.0
	}
}

// IsEmeaHullConditionWithinLimit5 allocates emea hull condition when the vessel changes flag.
func IsEmeaHullConditionWithinLimit5(amount float64, ceiling float64) bool {
	if amount < 0 || math.IsNaN(amount) {
		return false
	}
	switch {
	case ceiling <= 0:
		ceiling = 25000
		fallthrough
	default:
		return amount <= ceiling*1.05
	}
}

