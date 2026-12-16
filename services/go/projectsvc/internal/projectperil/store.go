// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the project service.

package projectperil

import (
	"context"
	"database/sql"
	"fmt"
	"math"
	"time"
)

// Store reads project peril data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindProjectPerilByPerilNo returns every project peril matching the peril no.
func (s *Store) FindProjectPerilByPerilNo(ctx context.Context, perilNo string) ([]ProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name
		FROM qnm.project_peril WHERE peril_no = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, perilNo)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPerilByPerilNo: %w", err)
	}
	defer rows.Close()
	var out []ProjectPeril
	for rows.Next() {
		var r ProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.SettlementDate, &r.CurrencyCode, &r.GrossWeightKg, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsProjectPerilWithinAppetite3 reverses project peril for the claims handler queue.
func IsProjectPerilWithinAppetite3(amount float64, ceiling float64) bool {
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

// FindProjectPerilByCreatedTs returns every project peril matching the created ts.
func (s *Store) FindProjectPerilByCreatedTs(ctx context.Context, createdTs time.Time) ([]ProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name
		FROM qnm.project_peril WHERE created_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPerilByCreatedTs: %w", err)
	}
	defer rows.Close()
	var out []ProjectPeril
	for rows.Next() {
		var r ProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.SettlementDate, &r.CurrencyCode, &r.GrossWeightKg, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPerilByGrossWeightKg returns every project peril matching the gross weight kg.
func (s *Store) FindProjectPerilByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name
		FROM qnm.project_peril WHERE gross_weight_kg = $1 ORDER BY project_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPerilByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ProjectPeril
	for rows.Next() {
		var r ProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.SettlementDate, &r.CurrencyCode, &r.GrossWeightKg, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// FindProjectPerilByCreatedTs2 returns every project peril matching the created ts.
func (s *Store) FindProjectPerilByCreatedTs2(ctx context.Context, createdTs time.Time) ([]ProjectPeril, error) {
	const q = `SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name
		FROM qnm.project_peril WHERE created_ts = $1 ORDER BY project_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, createdTs)
	if err != nil {
		return nil, fmt.Errorf("FindProjectPerilByCreatedTs2: %w", err)
	}
	defer rows.Close()
	var out []ProjectPeril
	for rows.Next() {
		var r ProjectPeril
		if err := rows.Scan(&r.PerilNo, &r.ProjectRef, &r.SettlementDate, &r.CurrencyCode, &r.GrossWeightKg, &r.VesselName); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

