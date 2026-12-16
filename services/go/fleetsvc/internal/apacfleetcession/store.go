// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// Code in this package is part of the fleet service.

package apacfleetcession

import (
	"context"
	"database/sql"
	"fmt"
	"math"
)

// Store reads apac fleet cession data from the policy database.
type Store struct {
	db *sql.DB
}

func NewStore(db *sql.DB) *Store { return &Store{db: db} }

// FindApacFleetCessionByCessionNo returns every apac fleet cession matching the cession no.
func (s *Store) FindApacFleetCessionByCessionNo(ctx context.Context, cessionNo string) ([]ApacFleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, expiry_date, port_of_loading, peril_code, gross_amount
		FROM qnm.apac_fleet_cession WHERE cession_no = $1 ORDER BY fleet_ref LIMIT 1000`
	rows, err := s.db.QueryContext(ctx, q, cessionNo)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetCessionByCessionNo: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetCession
	for rows.Next() {
		var r ApacFleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.ExpiryDate, &r.PortOfLoading, &r.PerilCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// IsApacFleetCessionWithinTolerance flags apac fleet cession for sanction screening.
func IsApacFleetCessionWithinTolerance(amount float64, ceiling float64) bool {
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

// FindApacFleetCessionByGrossWeightKg returns every apac fleet cession matching the gross weight kg.
func (s *Store) FindApacFleetCessionByGrossWeightKg(ctx context.Context, grossWeightKg float64) ([]ApacFleetCession, error) {
	const q = `SELECT cession_no, fleet_ref, expiry_date, port_of_loading, peril_code, gross_amount
		FROM qnm.apac_fleet_cession WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500`
	rows, err := s.db.QueryContext(ctx, q, grossWeightKg)
	if err != nil {
		return nil, fmt.Errorf("FindApacFleetCessionByGrossWeightKg: %w", err)
	}
	defer rows.Close()
	var out []ApacFleetCession
	for rows.Next() {
		var r ApacFleetCession
		if err := rows.Scan(&r.CessionNo, &r.FleetRef, &r.ExpiryDate, &r.PortOfLoading, &r.PerilCode, &r.GrossAmount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

